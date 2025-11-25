#include <IRremote.h>
#define RECV_PIN 10

// Arduino Mega - Receveur de commandes chiffrées
#define IN1 5
#define IN2 4
#define IN3 6
#define IN4 7
#define ENA 2
#define ENB 8

IRrecv irrecv(RECV_PIN);
decode_results results;

// Variables pour la temporisation
unsigned long moveStartTime = 0;
unsigned long currentMoveDuration = 2000; // Durée par défaut
bool isMoving = false;
int currentDirection = -1; // -1 = arrêt, 0=avant, 1=arrière, 2=gauche, 3=droite

void setup(){
  pinMode(IN1,OUTPUT);
  pinMode(IN2,OUTPUT);
  pinMode(IN3,OUTPUT);
  pinMode(IN4,OUTPUT);
  pinMode(ENA,OUTPUT);
  pinMode(ENB,OUTPUT);

  Serial.begin(115200);
  irrecv.enableIRIn();
  stopMotors();
}

void loop(){
  if(irrecv.decode(&results)){
    Serial.println(results.value, HEX);

    switch(results.value){
      case 0xF700FF: //bouton direction haut
        startMovement(0, 1500); // Avance 3 secondes
        break;
      case 0xF7807F: //bouton direction bas
        startMovement(1, 1500); // Recule 3 secondes
        break;
      case 0xF720DF: //bouton R de la telecommande
        startMovement(2, 1000); // Gauche 1 seconde
        break;
      case 0xF7A05F: //bouton G de la telecommande
        startMovement(3, 1000); // Droite 1 seconde
        break;
      case 0xF740BF: //bouton off de la telecommande
        stopMovement();   
        break;
      default:
        break;          
    }
    irrecv.resume();
  }
  
  // Gestion de la temporisation
  if(isMoving && (millis() - moveStartTime >= currentMoveDuration)) {
    stopMovement();
  }
}

void startMovement(int direction, unsigned long duration) {
  moveStartTime = millis();
  currentMoveDuration = duration;
  isMoving = true;
  currentDirection = direction;
  
  stopMotors(); // Arrêt propre avant nouveau mouvement
  
  switch(direction) {
    case 0: // Avant
      moveForward();
      Serial.println("Avance - " + String(duration/1000) + " secondes");
      break;
    case 1: // Arrière
      moveBackward();
      Serial.println("Recule - " + String(duration/1000) + " secondes");
      break;
    case 2: // Gauche
      turnLeft();
      Serial.println("Gauche - " + String(duration/1000) + " secondes");
      break;
    case 3: // Droite
      turnRight();
      Serial.println("Droite - " + String(duration/1000) + " secondes");
      break;
  }
}

void stopMovement() {
  stopMotors();
  isMoving = false;
  currentDirection = -1;
  Serial.println("Arrêt");
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
}

void turnLeft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 150);
  analogWrite(ENB, 150);
}

void turnRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 150);
  analogWrite(ENB, 150);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}