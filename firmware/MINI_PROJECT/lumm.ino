 void lummm(){
    unsigned long currentMillis1 = millis();
  if (currentMillis1 - lastUpdate1 >= 1000) {
    lastUpdate1 = currentMillis1;
   int lum =analogRead(ldr);
   int lum1= map(lum,0,1023,0,100); 
   lcd.setCursor(0,0);
   lcd.print("   Eclairage :          ")  ;
   lcd.setCursor(0,1);
   lcd.print("      ");   
   lcd.print(lum1);
   lcd.print(" %          ");
}

 }
 