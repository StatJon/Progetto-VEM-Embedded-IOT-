#include <HelloWorld.h>
#include <Arduino.h>

HelloWorldClass::HelloWorldClass(){}
void HelloWorldClass::printHelloWorld(){
    Serial.print("Hello World");
}
