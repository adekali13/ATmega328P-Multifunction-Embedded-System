//•	Mesure de distance.
void diss(){

lcd.setCursor (0,0);
 lcd.print("la distance=     ");
  lcd.setCursor(0, 1);
  // print the number of seconds since reset:
delay(50);
digitalWrite(trig,LOW);
delayMicroseconds(5);
digitalWrite(trig,HIGH);
delayMicroseconds(10);
digitalWrite(trig,LOW);
x= pulseIn(echo,HIGH);  //le temps de pulse high en microseconds
d=x/57;   // d : distance = x temps ,x/1000000 en seconds, en divise sur 2 pour obtenire le temps darivve au object ,,, 350m\s la vitesse de son 35000cm\s,)
dur=millis();
if(dur-t>1000)
{
  if(d<400.0)
  {
 lcd.setCursor(0, 1);
 lcd.print("     ");
lcd.print(d);
lcd.print(" Cm          ");
t=millis();
  }else if (d>400) {lcd.setCursor(0, 1);lcd.print("ALLOWED RANGE    ");}
  }

}
