// ElectroBuddy (@ElectroBuddyIn)
// Project 04: Ultrasonic Mini Air-Defense Radar (Processing IDE)
// IMPORTANT:
// 1. Close Arduino IDE Serial Monitor before running this sketch.
// 2. Replace "COM3" below with your Arduino Uno's exact COM port.

import processing.serial.*;

Serial myPort;

String angle = "";
String distance = "";
String data = "";
String statusText = "ALL CLEAR";

float pixsDistance;
int iAngle = 90;
int iDistance = 400;
int index1 = 0;

void setup() {
  size(1200, 700);
  smooth();
  // Change "COM3" to match your Arduino COM port (e.g., "COM4" or "/dev/ttyUSB0")
  myPort = new Serial(this, "COM3", 9600);
  myPort.bufferUntil('.');
}

void draw() {
  // Motion blur fade effect
  noStroke();
  fill(0, 8);
  rect(0, 0, width, height - height * 0.08);

  fill(98, 245, 31);
  drawRadar();
  drawLine();
  drawObject();
  drawText();
}

void serialEvent(Serial myPort) {
  data = myPort.readStringUntil('.');
  if (data == null) return;
  data = trim(data);
  if (data.length() < 3) return;
  data = data.substring(0, data.length() - 1);

  index1 = data.indexOf(",");
  if (index1 > 0) {
    angle = data.substring(0, index1);
    distance = data.substring(index1 + 1, data.length());
    iAngle = int(angle);
    iDistance = int(distance);
  }
}

void drawRadar() {
  pushMatrix();
  translate(width / 2, height - height * 0.08);
  noFill();
  strokeWeight(2);
  stroke(98, 245, 31);

  arc(0, 0, width - width * 0.0625, width - width * 0.0625, PI, TWO_PI);
  arc(0, 0, width - width * 0.27, width - width * 0.27, PI, TWO_PI);
  arc(0, 0, width - width * 0.479, width - width * 0.479, PI, TWO_PI);
  arc(0, 0, width - width * 0.687, width - width * 0.687, PI, TWO_PI);

  line(-width / 2, 0, width / 2, 0);
  for (int a = 30; a <= 150; a += 30) {
    line(0, 0, (-width / 2) * cos(radians(a)), (-width / 2) * sin(radians(a)));
  }
  popMatrix();
}

void drawObject() {
  pushMatrix();
  translate(width / 2, height - height * 0.08);
  strokeWeight(9);
  stroke(255, 25, 25);

  pixsDistance = iDistance * ((height - height * 0.1666) * 0.025);
  if (iDistance < 40 && iDistance > 0) {
    line(
      pixsDistance * cos(radians(iAngle)),
      -pixsDistance * sin(radians(iAngle)),
      (width - width * 0.505) * cos(radians(iAngle)),
      -(width - width * 0.505) * sin(radians(iAngle))
    );
  }
  popMatrix();
}

void drawLine() {
  pushMatrix();
  strokeWeight(9);
  stroke(30, 250, 60);
  translate(width / 2, height - height * 0.08);
  line(0, 0, (height - height * 0.12) * cos(radians(iAngle)), -(height - height * 0.12) * sin(radians(iAngle)));
  popMatrix();
}

void drawText() {
  pushMatrix();
  fill(0);
  noStroke();
  rect(0, height - height * 0.075, width, height);

  if (iDistance < 40 && iDistance > 0) {
    statusText = "TARGET DETECTED!";
    fill(255, 40, 40);
  } else {
    statusText = "ALL CLEAR";
    fill(98, 245, 31);
  }

  textSize(22);
  text("ElectroBuddy Radar", width * 0.03, height - height * 0.025);
  text("Status: " + statusText, width * 0.28, height - height * 0.025);
  text("Angle: " + iAngle + "°", width * 0.58, height - height * 0.025);

  if (iDistance < 40 && iDistance > 0) {
    text("Distance: " + iDistance + " cm", width * 0.76, height - height * 0.025);
  } else {
    text("Distance: > 40 cm", width * 0.76, height - height * 0.025);
  }
  popMatrix();
}
