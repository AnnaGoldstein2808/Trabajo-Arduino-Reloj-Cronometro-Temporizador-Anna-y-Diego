#include <InvertedTM1638.h>
#include <TM1638.h>
#include <TM1638QYF.h>
#include <TM1640.h>
#include <TM16XX.h>
#include <TM16XXFonts.h>
//Añadimos librerías para control de TM1638

#define DATA 2
#define CLOCK 3 //Escribimos los pines para el control de TM1638
#define STROBE 4

TM1638 mode(DATA, CLOCK, STROBE);

int horas_reloj=0;
int minutos_reloj=0;
int segundos_reloj=0;
int tiempo_reloj[3]={horas_reloj,minutos_reloj,segundos_reloj};
unsigned long actualizacion=0;

void setup(){
  Serial.begin(9600);
}
void actualizar_tiempo_reloj(){//Esta función permite actualizar tiempo sin importar el modo en el que esté (llamaremos a la función en los tres modos)
  if ((millis() - actualizacion) >= 1000){//si ha pasado más de 1 segundo desde la última actualización
    actualizacion = millis();
    tiempo_reloj[2]++;//aumenta 1 segundo

    if (tiempo_reloj[2] > 59) {//si segundos mayores 59
      tiempo_reloj[2] = 0;//segundos igual a 0
      tiempo_reloj[1]++;//aumentar 1 minuto 
      if (tiempo_reloj[1] > 59) {//si minutos mayores de 59
        tiempo_reloj[1] = 0;//minutos igual a 0
        tiempo_reloj[0]++;//sumamos 1 hora
        if (tiempo_reloj[0] > 23){ //si horas mayores de 23 
          tiempo_reloj[0] = 0;//horas igual a 0
        }
      }
    }
  }
}
void reloj(){
  char tiempo_str[9]; 
  bool inicio = true;

  //Indicamos usuario función botones
  Serial.println("MODO RELOJ");Serial.println("- Botón 1: aumenta horas");Serial.println("- Botón 2: resta horas");Serial.println("- Botón 3: aumenta minutos");
  Serial.println("- Botón 4: resta minutos");Serial.println("- Botón 5: aumenta segundos");Serial.println("- Botón 6: resta segundos");
  Serial.println("- Botón 8: SALIR MODO RELOJ");

  do{
    byte boton_reloj = mode.getButtons();
    switch (boton_reloj){
      case 1: //pulsamos botón 1
        tiempo_reloj[0]++;//Sumamos 1 hora
        if (tiempo_reloj[0]>23){ //si las horas son mayores que 23
          tiempo_reloj[0]=0;//horas pasan a cero
          
        }delay(200);
        break;
      case 2: //pulsamos botón 2
        tiempo_reloj[0]--;//Restamos 1 hora
        if(tiempo_reloj[0]<0){//Si las horas son menores que 0
          tiempo_reloj[0]=23;//horas pasan a 23
        }delay(200);
        break;
      case 4: //pulsamos botón 3
        tiempo_reloj[1]++;//sumamos 1 minuto
        if(tiempo_reloj[1]>59){//si minutos son mayores que 59
          tiempo_reloj[1]=0;//minutos=0
        }delay(200);
        break;
      case 8: //pulsamos botón 4
        tiempo_reloj[1]--; //restamos 1 minuto
        if(tiempo_reloj[1]<0){//si minutos menor que 0
          tiempo_reloj[1]=59;//minutos igual a 59
        }delay(200);
        break;
      case 16: //pulsamos botón 5
        tiempo_reloj[2]++; //sumamos 1 segundo
        if(tiempo_reloj[2]>59){//si segundos mayor que 59
          tiempo_reloj[2]=0;//segundos igual a 0
        }delay(200);
        break;
      case 32: //pulsamos botón 6
        tiempo_reloj[2]--; //restamos 1 segundo
        if(tiempo_reloj[2]<0){//si tiempo menor que 0
          tiempo_reloj[2]=59;//segundos igual a 59
        }delay(200);
        break;
      case 128://pulsamos botón 8
        inicio=false;//inicio pasa a falso y por tanto salimos bucle (condición del "do while")
        break;
      default: break;
    }
    actualizar_tiempo_reloj();//llamamos a la función actualizar_tiempo_reloj

    sprintf(tiempo_str, "%02d.%02d.%02d", tiempo_reloj[0], tiempo_reloj[1], tiempo_reloj[2]);//metemos el vector tiempo_reloj en el vector tiempo_str.
    mode.setDisplayToString(tiempo_str);//enseñamos el tiempo por el display del TM1638
    
  }while (inicio);//al pulsar botón 8 sale del bucle y de la función
}

void cronometro() {
  bool inicio = false;//nos indica si está contando
  unsigned long tiempo_inicio = 0; // segundos_cuenta para saber cuando empieza el cronómetro
  long segundos_cuenta = 0;// segundos_cuenta del cronómetro
  int boton_crono = 0;
  char tiempo_str[9]; // generamos un vector de charácteres para escribir la hora

  //Indicamos usuario función botones
  Serial.println("MODO CRONOMETRO");Serial.println("- Botón 1: inicia y reinicia cuenta");Serial.println("- Botón 2: para/reanuda cronómetro");
  Serial.println("- Botón 8: SALIR MODO CRONOMETRO");

  do {
    byte boton_mode = mode.getButtons();//cogemos los bytes de los botones del TM1638

    switch (boton_mode) { // traducimos los bits a número de botón
      case 1: boton_crono = 1; break;//1 bit botón 1
      case 2: boton_crono = 2; break;//2 bits botón 2
      case 4: boton_crono = 3; break;//4 bits botón 3
      case 8: boton_crono = 4; break;//8 bits botón 4
      case 16: boton_crono = 5; break;
      case 32: boton_crono = 6; break;
      case 64: boton_crono = 7; break;
      case 128: boton_crono = 8; break;
      default: boton_crono = 0;//si no se pulsa ningún botón 
    }

    if (boton_crono == 1) {//si pulsamos botón 1
      inicio = true;// iniciamos la cuenta
      segundos_cuenta = 0;// reiniciamos segundos_cuenta de 
      tiempo_inicio = millis();//segundos_cuenta de inicio es igual al segundos_cuenta que lleve el programa encendido (en milisegundos)
      delay(200);
    }

    if (boton_crono == 2) {//si pulsamos botón 2
      if (inicio) {//si está el cronómetro en marcha
        inicio = false;//paramos cronómetro
      } else {//si el cronómetro está apgado
        inicio = true;//reanudamos el cronómetro
        tiempo_inicio = millis() - (segundos_cuenta * 1000);//corregimos segundos_cuenta de inicio (en milisegundos)
      }
      delay(200);
    }

    if (inicio) {//si está el cronómetro en marcha
      segundos_cuenta = (millis() - tiempo_inicio) / 1000;//restamos segundos_cuenta que lleva el programa encendido menos el segundos_cuenta de inicio, lo convertimos en segundos
    }

    int horas = segundos_cuenta / 3600; //covertimos en horas, quedandonos con un número entero
    int minutos = (segundos_cuenta % 3600) / 60;//convertimos en minutos, quedándonos con el resto de las horas y cogiendo un número entero al dividir entre 60 
    int segundos = segundos_cuenta % 60;//nos quedamos con el restos de los minutos, dando los segundos

    actualizar_tiempo_reloj();//actualizamos el tiempo del reloj

    sprintf(tiempo_str, "%02d.%02d.%02d", horas, minutos, segundos);//metemos las variables de segundos_cuenta en el vector.
    mode.setDisplayToString(tiempo_str);//enseñamos el tiempo por el display del TM1638

  }while(boton_crono != 8); //salimos del bucle con botón 8
}
void temporizador(){
  bool inicio = false;
  int horas=0;
  int minutos=0;
  int segundos=0;
  int segundos_cuenta;
  int segundos_seleccionados;
  unsigned long tiempo_inicio;
  char tiempo_str[9];
  byte boton_temporizador;

  //Indicamos usuario función botones
  Serial.println("MODO TEMPORIZADOR");Serial.println("- Botón 1: para/reanuda cuenta atrás");Serial.println("- Botón 2: aumenta horas");Serial.println("- Botón 3: resta horas");
  Serial.println("- Botón 4: aumenta minutos");Serial.println("- Botón 5: resta minutos");Serial.println("- Botón 6: aumenta segundos");Serial.println("- Botón 7: resta segundos");
  Serial.println("- Botón 8: SALIR MODO TEMPORIZADOR");

  do{
    boton_temporizador = mode.getButtons();
    
    switch (boton_temporizador){
      case 1: //pulsamos botón 1
       if (inicio == false){//si está el temporizador parado
         inicio = true;// iniciamos la cuenta 
          tiempo_inicio = millis();
        }
        else{//si está en marcha
          inicio = false;//paramos cuenta
        }delay(200);
      break;
      case 2: //pulsamos botón 2
        horas++;//sumamos 1 hora
        delay(200);
      break;
      case 4: //pulsamos botón 3
        horas--;//restamos 1 hora
        if(horas<0){//si horas menor que 0
          horas=0;
        }delay(200);
      break;
      case 8: //pulsamos botón 4
        minutos++;//aumentamos 1 minuto
        if(minutos>59){//si minutos mayor que 59
          minutos=0;//minutos igual a 0
          horas++;//sumamos 1 hora
        }delay(200);
      break;
      case 16: //pulsamos botón 5
        minutos--;//restamos 1 minuto
        if(minutos<0){//si minutos menor que 0
          minutos=0;//minutos igual a 0
        } delay(200); 
      break;
      case 32: //pulsamos botón 6
        segundos++;//aumentamos 1 segundo
        if(segundos>59){//si segundos mayor que 59
          segundos=0;//segundos igual a 0
          minutos++;//sumamos 1 minuto
        }delay(200);
      break;
      case 64://pulsamos botón 7
        segundos--;//restamos 1 segundo
        if(segundos<0){//si segundos menor que 0
          segundos=0;
        }delay(200);
      break;
      case 128:break;
      default: break;
    }

    if (inicio) {//si está el temporizador está en marcha
      segundos_seleccionados=horas*3600+minutos*60+segundos; //pasamos las horas y minutos a segundos
      segundos_cuenta = segundos_seleccionados - (millis() - tiempo_inicio) / 1000;//restamos el tiempo seleccionado menos el tiempo que va pasando
      delay(100);
      if(segundos_cuenta<=0){//si la cuenta llega a 0
        segundos_cuenta=0;
        mode.setLEDs(0xFFFF);//todos los leds del TM1638 encendidos
        inicio=false;//paramos cuenta
      }
      horas = segundos_cuenta / 3600; //covertimos segundos_cuenta en horas, quedandonos con un número entero
      minutos = (segundos_cuenta % 3600) / 60;//convertimos segundos_cuenta en minutos, quedándonos con el resto de las horas y cogiendo un número entero al dividir entre 60 
      segundos = segundos_cuenta % 60;
    }
    actualizar_tiempo_reloj();//llamamos a la función actualizar_tiempo_reloj

    sprintf(tiempo_str, "%02d.%02d.%02d", horas, minutos, segundos);//metemos las variables de segundos_cuenta en el vector.
    mode.setDisplayToString(tiempo_str);//enseñamos el tiempo por el display del TM1638

  }while(boton_temporizador!=128);//al pulsar botón 8 sale del bucle y de la función
}

void loop(){
  int boton;
  byte boton_mode = mode.getButtons();//cogemos los bytes de los botones del TM1638

  //Indicamos usuario función botones
  Serial.println("SELECCIONA MODO");Serial.println("- Botón 1: Modo RELOJ");Serial.println("- Botón 2: Modo CRONOMETRO");Serial.println("- Botón 3: Modo TEMPORIZADOR");

  switch (boton_mode) { // traducimos los bits a número de botón
    case 1: boton= 1; break;//1 bit botón 1
    case 2: boton = 2; break;//2 bits botón 2
    case 4: boton = 3; break;//4 bits botón 3
    case 8: boton = 4; break;//8 bits botón 4
    case 16: boton = 5; break;
    case 32: boton = 6; break;
    case 64: boton = 7; break;
    case 128: boton = 8; break;
    default: boton = 0;//si no se pulsa ningún botón 
  }
  
  if(boton==1){//si no se pulsa botón
    reloj();//comenzamos función reloj
  }else if (boton==2){//si pulsamos botón 2
    cronometro();//comenzamos función cronómetro
  }else if(boton==3){//si pulsamos boton 3
    temporizador();//comenzamos función temporizador
  }else{//si pulsamos botón 1 o cualquier otro botón
    mode.setDisplayToString("88888888");//la pantalla enciende todos los segmentos
    mode.setLEDs(0xFFFF);//se encienden todos los leds
    //se enseña que el dispositivo funciona
    actualizar_tiempo_reloj();    
  }
}
