// ******** Моделирование падения парашютиста **** 
// ******** (С) Степан Воротницкий *************** 
// **************************************** вер. 1

#include <eCOM.h> // общие определения констант для учебного стенда
#include <eGFX.h> //TFT дисплей и клавиатура           

const double g = 10; //ускорение свободного падения 
double y = 0; //текущая координата  y
double dy = 0; //изменение координаты y за время дельта t
double x = 0; // текущая координата x
double dx = 0; // изменение координаты x
double t = 0; // текущее время
double dt = 0.01; // изменение времени
double vx = 0; // текущая скорость вдоль координаты x 
double vnx = 0; // новая скорость вдоль координаты x 
double dvx = 0; // изменение скорости по координате x
double vy = 0; // текущая скорость вдоль координаты y
double vny = 0; // новая скорость по координате y
double dvy = 0; // изменение скорости по координате x
double dv = 0; // изменение общей скорости
double V=60;  //скорость самолета
double k = 80; //коэфициент сопротивления воздуха
double m = 12; // масса парашюта
double M = 70; // масса человека
double T = 6; // время полета без парашюта

// ********************** SETUP **********
void setup() {   
  Wire.begin(); 
  Serial.begin(9600); 
  Serial.println ();

  t=T;   //начальный момент времени (в момент раскрытия парашюта)
  vx=V;  //начальная проекция скорости на ось x
  vy=g*T;
  x=vx*T;
  y=g*(T*T)/2;

  do  
  {
    Serial.print (t); Serial.print ("    ");
    Serial.print (x); Serial.print ("    ");
    Serial.print (y); Serial.print ("    ");
    Serial.print (vx); Serial.print ("    ");
    Serial.print (vy); Serial.print ("    ");
    t=t+dt; 
    dvx=-k*vx/(M+m)*dt;
    vnx = vx+dvx;
    dx= (vx+vnx)/2*dt;
    x=x+dx;
    vx=vnx;

    dvy=(g-((k*vy)/(M+m)))*dt;
    vny = vy+dvy;
    dy= (vy+vny)/2*dt;
    y=y+dy;
    vy=vny;
    dv = sqrt(dvx*dvx+dvy*dvy);
    Serial.print (dvx); Serial.print ("    ");
    Serial.print (dvy); Serial.print ("    ");
    Serial.print (dv); Serial.println();
  }
  while (dv > 0.001);

} // ***** END SETUP ******

void loop() { 
} 
