// Smart Motion Detecting Light System Using Multiple IR Sensors
// Arduino UNO
//
// Sensor 1 (Room 1 entry) -> D2
// Sensor 2 (Room 2 entry) -> D3
// Sensor 3 (Return to Room 1) -> D4
// Room 1 LED -> D8
// Room 2 LED -> D9
//
// Logic:
// S1 or S3 detects an object -> Room 1 light ON, Room 2 light OFF
// S2 detects an object       -> Room 2 light ON, Room 1 light OFF
// Both lights are OFF at startup.
//
// NOTE:
// This version assumes your IR sensor output is HIGH when an object is detected.
// If your module outputs LOW on detection, change HIGH to LOW in the
// three detection conditions below.

const int sensor1 = 2;
const int sensor2 = 3;
const int sensor3 = 4;

const int led1 = 8;
const int led2 = 9;

int currentRoom = 0;  // 0 = no room selected, 1 = Room 1, 2 = Room 2

void setup() {
  pinMode(sensor1, INPUT);
  pinMode(sensor2, INPUT);
  pinMode(sensor3, INPUT);

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);

  // Start with both room lights OFF
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
}

void loop() {
  int s1 = digitalRead(sensor1);
  int s2 = digitalRead(sensor2);
  int s3 = digitalRead(sensor3);

  // Sensor 1 or Sensor 3 selects Room 1
  if ((s1 == HIGH || s3 == HIGH) && currentRoom != 1) {
    digitalWrite(led1, HIGH);
    digitalWrite(led2, LOW);
    currentRoom = 1;
  }
  // Sensor 2 selects Room 2
  else if (s2 == HIGH && currentRoom != 2) {
    digitalWrite(led1, LOW);
    digitalWrite(led2, HIGH);
    currentRoom = 2;
  }
}
