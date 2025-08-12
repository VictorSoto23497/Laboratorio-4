//-----------------------------------------------------
//Universidad del Valle de Guatemala
//BE3029- Electrónica Digital 2
//Victor Soto
//7/21/25
//Ejemplo: Hola Mundo
//Mcu:ESP32 dev kit
//-----------------------------------------------------

//-----------------------------------------------------
//Librerias
//-----------------------------------------------------
//-----------------------------------------------------
#include <Arduino.h>
#include <stdint.h>
#include "driver/ledc.h"
//-----------------------------------------------------
//LEDS y Botones
//-----------------------------------------------------
const int LEDPins[3]={13,12,14};


#define BTN1 15

#define BTN2 19
#define BTN3 4
#define BTN4 18

//-----------------------------------------------------
//Variables del Servo
//-----------------------------------------------------
const int pinServo = 25; // Pin del servo(Que tengan PWM)
const int canalPWM = 0;  // Canal 0 de PWM(0-16)
const int canalPWM2 = 1;
const int canalPWM3 = 2;
const int canalServo=3;
const int frecuencia = 50; // 50 Hz (20 ms) 
const int resolucion = 6; // bits (0-64)


int selec=0;
int cont1=0;
int cont2=0;
int cont3=0;
int cont4=0;

void LED1(void);
void LED2(void);
void LED3(void);
void motor(void);
void IRAM_ATTR BTN1_ISR(void);
void IRAM_ATTR BTN2_ISR(void);


void initBoton1(void);
volatile bool btn1pressed;
volatile uint32_t lastISRbtn1=0;

void initBoton2(void);
volatile bool btn2pressed;
volatile uint32_t lastISRbtn2=0;


void IRAM_ATTR BTN3_ISR(void);
void IRAM_ATTR BTN4_ISR(void);


void initBoton3(void);
volatile bool btn3pressed;
volatile uint32_t lastISRbtn3=0;

void initBoton4(void);
volatile bool btn4pressed;
volatile uint32_t lastISRbtn4=0;









void IRAM_ATTR BTN1_ISR(void){
  uint32_t tiempoActual = millis();
  if (tiempoActual - lastISRbtn1 > 150) {
    btn1pressed = true;
    selec++;
    lastISRbtn1 = tiempoActual;
  }
}

void IRAM_ATTR BTN3_ISR(void){
  uint32_t tiempoActual3 = millis();
  if (tiempoActual3 - lastISRbtn3 > 150) {
    btn3pressed = true;
    cont4++;
    lastISRbtn3 = tiempoActual3;
  }
}

void IRAM_ATTR BTN4_ISR(void){
  uint32_t tiempoActual4 = millis();
  if (tiempoActual4 - lastISRbtn4 > 150) {
    btn4pressed = true;
    cont4--;
    lastISRbtn4 = tiempoActual4;
  }
}






void IRAM_ATTR BTN2_ISR(void){
  uint32_t tiempoActual2 = millis();
  if (tiempoActual2 - lastISRbtn2 > 150) {
    btn2pressed = true;
    if(selec==1){
      cont1++;
    }
    if(selec==2){
      cont2++;
    }
    if(selec==3){
      cont3++;
    }
    lastISRbtn2 = tiempoActual2;
  }
}



const int pulsoMin = 500;   // 0 grados
const int pulsoMax = 2400;  // 180 grados



//******************************************/
// Definiciones
//******************************************/
#define LED 2
//Canal escogido
#define pwmc 0
//Escoger frecuencia si se cambia se hace una variable
#define freqPWM 100
//Escoger resolución 1 a 16 bits
#define reso 16
#define dutyCycle 0
void initPWM(void);


//******************************************/
// Prototipos de funciones
//******************************************/
//******************************************/
// Variables globales
//******************************************/
//******************************************/
// ISRs Rutinas de Interrupcion
//******************************************/
//******************************************/
// Configuracion
//******************************************/
void setup() {
  Serial.begin(115200);
  initBoton1();
  initBoton2();
  initBoton3();
  initBoton4();
  pinMode(LEDPins[0],OUTPUT);
  pinMode(LEDPins[1],OUTPUT);
  pinMode(LEDPins[2],OUTPUT);
  for (int i=0; i<3;i++){
    digitalWrite(LEDPins[i],LOW);
  }
  ledcSetup(canalPWM,frecuencia,resolucion);//Canal,frecuencia,resolucion
  ledcAttachPin(LEDPins[0],canalPWM);//Pin y Canal

  ledcSetup(canalPWM2,frecuencia,resolucion);//Canal,frecuencia,resolucion
  ledcAttachPin(LEDPins[1],canalPWM2);//Pin y Canal

  ledcSetup(canalPWM3,frecuencia,resolucion);//Canal,frecuencia,resolucion
  ledcAttachPin(LEDPins[2],canalPWM3);

  ledcSetup(canalServo,frecuencia,16);//Canal,frecuencia,resolucion
  ledcAttachPin(pinServo,canalServo);


}
//******************************************/
// Loop Principal
//******************************************/
void loop() {
  if (btn1pressed){
    btn1pressed = false;
  }


  if (btn2pressed){
    btn2pressed = false;
  }
  if (btn3pressed){
    btn3pressed = false;
  }
  if (btn4pressed){
    btn4pressed = false;
  }

  if(selec>4){
    selec=0;
  }

  Serial.println("Contador 4");
  Serial.println(cont4);

  motor();
  switch (selec)
  {
  case 1:
    Serial.println("Led 1");
    LED1();
    break;
  case 2:
    Serial.println("Led 2");
    LED2();
    break;
  case 3:
    Serial.println("Led 3");
    LED3();
    break;
  case 4:
    Serial.println("Motor");
    motor();
  default:
    break;
  }
}
// Otras funciones
//******************************************/
void initBoton1(void){
  pinMode(BTN1,INPUT);
  attachInterrupt(BTN1,&BTN1_ISR,RISING);
}

void initBoton2(void){
  pinMode(BTN2,INPUT);
  attachInterrupt(BTN2,&BTN2_ISR,RISING);
}

void initBoton3(void){
  pinMode(BTN3,INPUT);
  attachInterrupt(BTN3,&BTN3_ISR,RISING);
}

void initBoton4(void){
  pinMode(BTN4,INPUT);
  attachInterrupt(BTN4,&BTN4_ISR,RISING);
}


void LED1(void){
if(cont1>5){
    cont1=0;
  }
  switch (cont1)
  {
  case 0:
    ledcWrite(canalPWM,0);
    break;
  case 1:
    ledcWrite(canalPWM,10);
    break;
  case 2:
    ledcWrite(canalPWM,20);
    break;
  case 3:
    ledcWrite(canalPWM,40);
    break;
  case 4:
    ledcWrite(canalPWM,64);
    break;
  default:
    break;
  }
}

void LED2(void){
if(cont2>5){
    cont2=0;
  }
  switch (cont2)
  {
  case 0:
    ledcWrite(canalPWM2,0);
    break;
  case 1:
    ledcWrite(canalPWM2,10);
    break;
  case 2:
    ledcWrite(canalPWM2,20);
    break;
  case 3:
    ledcWrite(canalPWM2,40);
    break;
  case 4:
    ledcWrite(canalPWM2,64);
    break;
  default:
    break;
  }
}

void LED3(void){
if(cont3>5){
    cont3=0;
  }
  switch (cont3)
  {
  case 0:
    ledcWrite(canalPWM3,0);
    break;
  case 1:
    ledcWrite(canalPWM3,10);
    break;
  case 2:
    ledcWrite(canalPWM3,20);
    break;
  case 3:
    ledcWrite(canalPWM3,40);
    break;
  case 4:
    ledcWrite(canalPWM3,64);
    break;
  default:
    break;
  }
}

void motor(void){
if(cont4>5){
    cont4=5;
  }
if(cont4<0){
    cont4=0;
  }
  int pulso_us;
  switch (cont4) {
    case 0: pulso_us = 500;ledcWrite(canalPWM,0);ledcWrite(canalPWM2,0);ledcWrite(canalPWM3,0); break;   // 0°
    case 1: pulso_us = 900;  ledcWrite(canalPWM,64);ledcWrite(canalPWM2,0);ledcWrite(canalPWM3,0); break;   // 45°
    case 2: pulso_us = 1300;  ledcWrite(canalPWM,0); ledcWrite(canalPWM2,64);ledcWrite(canalPWM3,0); break;  // 90°
    case 3: pulso_us = 1700; ledcWrite(canalPWM,0); ledcWrite(canalPWM2,0); ledcWrite(canalPWM3,64); break;  // 135°
    case 4: pulso_us = 2100; ledcWrite(canalPWM,0);ledcWrite(canalPWM2,0);ledcWrite(canalPWM3,0); break;  // 180°
    case 5: pulso_us = 2400; ledcWrite(canalPWM,0);ledcWrite(canalPWM2,0);ledcWrite(canalPWM3,0); break;  
    default: pulso_us = 1500; break; 
  }
  uint32_t valorPWM = (uint32_t)((pulso_us * 65535UL) / 20000UL);
  ledcWrite(canalServo, valorPWM);
}