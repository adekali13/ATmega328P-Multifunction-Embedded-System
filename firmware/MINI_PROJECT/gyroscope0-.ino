// •	La position de la carte selon les deux axe X et Y
void gyr()
{
   int val=mpy-mpu6050.getAngleY();
   int val2=mpx-mpu6050.getAngleX();
  lcd.setCursor(0,0);
  lcd.print(" rotate carte <> ");
  lcd.setCursor(0,1);
  lcd.print("ongle=");
  lcd.print (val);
  lcd.print(" / ");
  lcd.print(val2);
  lcd.print("     ");
    mpu6050.update();
 
}