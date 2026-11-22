void setup() {
  Serial.begin(9600); // initialize serial communications
  Serial.setTimeout(10); // set the timeout for parseInt

  pinMode(A5, INPUT); // joystick Vrx
  pinMode(A4, INPUT); // joystick Vry
  pinMode(A2, INPUT); // potentiometer

  pinMode(3, OUTPUT); // red
  pinMode(5, OUTPUT); // green
  pinMode(9, OUTPUT); // blue
}

void loop() {
  if (Serial.available() > 0) {   // if there's serial data
    // int inByte = Serial.read();   // read it
    // Serial.println(inByte);       // send it back as raw binary data
    
    // read values from port
    int rL = Serial.parseInt();
    int gL = Serial.parseInt();
    int bL = Serial.parseInt();

    if (Serial.read() == '\n') {
      // use it to set the LED color
      analogWrite(3, rL);
      analogWrite(5, gL);
      analogWrite(9, bL);
    }

    // Serial.print("Set RGB: ");
    // Serial.print(rL);
    // Serial.print(",");
    // Serial.print(gL);
    // Serial.print(",");
    // Serial.println(bL);
  }
  
  Serial.print(analogRead(A5)); //rS, joy x
  Serial.print(",");
  Serial.print(analogRead(A4)); //gS, joy y
  Serial.print(",");
  Serial.println(analogRead(A2)); //bS, pot
  delay(50);
}