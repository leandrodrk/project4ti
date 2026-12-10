#pragma once
#include <string>
#include <cctype>
#include <deque>
#include <cstdlib>
typedef bool boolean;
#define A0 14
#define A1 15
#define A2 16
#define A3 17
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2
struct String { std::string s; String(const char*c=""):s(c){} String(char c):s(1,c){} String(int v):s(std::to_string(v)){} String(long v):s(std::to_string(v)){} String(unsigned long v):s(std::to_string(v)){} String(std::string x):s(x){} };
inline String operator+(const String&a,const String&b){return String(a.s+b.s);}
inline String operator+(const char*a,const String&b){return String(std::string(a)+b.s);}
inline String operator+(const String&a,const char*b){return String(a.s+b);}
struct SerialT{ std::string out; std::deque<char> in;
 void begin(long){} void print(String t){out+=t.s;} void println(String t){out+=t.s+"\n";}
 int available(){return in.size();} int read(){ if(in.empty()) return -1; char c=in.front(); in.pop_front(); return c;} };
extern SerialT Serial;
extern unsigned long fakeMillis; extern int pinDigital[20]; extern int pinAnalog[20]; extern int pwm[20]; extern int lastTone;
int analogRead(int); int digitalRead(int); void digitalWrite(int,int); void analogWrite(int,int); void pinMode(int,int);
unsigned long millis(); void tone(int,int,int); long random(long); long random(long,long); void randomSeed(long);
long map(long,long,long,long,long);
template<class T,class L,class H> T constrain(T x,L l,H h){return x<l?l:(x>h?h:x);}
