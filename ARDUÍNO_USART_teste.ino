const int ledPin = 13;
int piscando = 0;
int Control = 1;


void setup() {
Serial.begin(9600);
Serial1.begin(9600);
pinMode(ledPin, OUTPUT);
}
 
void loop()
{
   digitalWrite(ledPin, HIGH);  
   if (Control == 0){
     if (Serial1.available()) {
       char caractere = Serial1.read();
       Serial.print("Char Received =");
       Serial.println(caractere);
       if(caractere == 'T') {
         Serial1.write('S');
         delay(100);
       }
     }
   }

  if (Control == 1){
      Serial1.write('M');
     if (Serial1.available()){
        char caractere = Serial1.read();
        if (caractere == 'P'){
            Serial.print("Char Received =");
            Serial.println(caractere);
            delay(100);
        }
     }
  }
}

 
