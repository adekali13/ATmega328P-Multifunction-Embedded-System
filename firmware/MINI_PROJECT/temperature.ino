void d2dht(){
    //•	Mesure de température et humidité extérieur.
   unsigned long currentMillis = millis();
  if (currentMillis - lastUpdate >= updateInterval) {
    lastUpdate = currentMillis;
    int temperature = dht.readTemperature();
    int humidity = dht.readHumidity();
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperature);
    lcd.print(" C      ");
    lcd.setCursor(0, 1);
    lcd.print("Humidity: ");
    lcd.print(humidity);
    lcd.print("%    ");
    digitalWrite(in2,LOW);
    digitalWrite(in1,LOW);     
  }

  
}

