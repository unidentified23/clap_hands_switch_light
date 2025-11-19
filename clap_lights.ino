int Sensor = A0;
int clap = 0;
int whitepin = 13;
long detection_range_start  = 0;
long detection_range = 0;
boolean status_lights = false;

 // by www.andprof.com
void  setup() {
  Serial.begin(9600);

  // put your setup code here, to run once:
  pinMode(Sensor, INPUT);
  pinMode(whitepin, OUTPUT);
 
}
  
void loop() {
  // put your main code here, to run repeatedly:
  int status_sensor = analogRead(Sensor); // reads analog data from sound Sensor
  Serial.println(status_sensor);
  int threshold = 60;

  if (status_sensor  > threshold)
  {
    if (clap == 0)
    {
      detection_range_start = detection_range  = millis();
      clap++;
    }
    else if (clap > 0 && millis()-detection_range  >= 200)
    {
      detection_range = millis();
      clap++;
    }
  }
  if (millis()-detection_range_start >= 800)
  {
    if (clap == 2)
    {
      if (!status_lights)
        {
          status_lights = true;
            digitalWrite(whitepin, HIGH);

            
        }
        else if (status_lights)
        {
          status_lights = false;
           digitalWrite(whitepin, LOW);
        
        }
    }
    clap = 0;
  }
  
}