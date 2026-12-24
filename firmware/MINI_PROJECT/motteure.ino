void mott(){  
 int val=analogRead(pot);
 int vit=map(val,0,1023,0,255);
 int vitesse=map(vit,0,255,0,100);
 bool dt=digitalRead(bp);
 delay(75);
 if(dt==LOW)
 { etatbp=!etatbp; lcd.clear();}
 if(etatbp==0)
 {lcd.setCursor(0,0);
  lcd.print("sense de RT: D  ");
  lcd.setCursor(0,1);
  lcd.print("vitesse=");
  lcd.print(vitesse);
  lcd.print(" %      ");
  digitalWrite(in1,HIGH);
  digitalWrite(in2,LOW);
  analogWrite(EN,vit); }
 if(etatbp==1){
  lcd.setCursor(0,0);
  lcd.print("sense de RT: G  ");   
  lcd.setCursor(0,1);
  lcd.print("vitesse=");
  lcd.print(vitesse);
  lcd.print(" %      ");
  digitalWrite(in2,HIGH);
  digitalWrite(in1,LOW);
  analogWrite(EN,vit);
 }
}
