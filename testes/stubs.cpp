#include "Arduino.h"
SerialT Serial; unsigned long fakeMillis=0; int pinDigital[20]; int pinAnalog[20]; int pwm[20]; int lastTone=0;
int analogRead(int p){return pinAnalog[p];} int digitalRead(int p){return pinDigital[p];}
void digitalWrite(int p,int v){pinDigital[p]=v;} void analogWrite(int p,int v){pwm[p]=v;} void pinMode(int,int){}
unsigned long millis(){return fakeMillis;} void tone(int,int f,int){lastTone=f;}
long random(long m){return std::rand()%m;} long random(long a,long b){return a+std::rand()%(b-a);} void randomSeed(long s){std::srand(s);}
long map(long x,long a,long b,long c,long d){return (x-a)*(d-c)/(b-a)+c;}
