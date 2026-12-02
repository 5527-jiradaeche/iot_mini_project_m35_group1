// โปรเจกต์: ถังขยะอัจฉริยะแจ้งเตือนด้วยเสียงเมื่อเต็ม (Smart Trash Bin Alert)
// บอร์ด: ESP32
// อุปกรณ์: เซ็นเซอร์ Ultrasonic (HC-SR04) และ Active Buzzer

// กำหนดขา Pin ที่เชื่อมต่อกับ ESP32
const int trigPin = 5;
const int echoPin = 18;
const int buzzerPin = 19;

// ตั้งค่าระยะห่างจากเซ็นเซอร์ถึงระดับขยะที่ถือว่า "เต็ม" (หน่วยเป็นเซนติเมตร)
// เช่น ถังสูง 40 ซม. ตั้งค่าไว้ที่ 10 ซม. หมายถึงเมื่อขยะสูงขึ้นมาจนเหลือระยะห่าง 10 ซม. จากฝาถัง ให้แจ้งเตือน
const int fullDistance = 10;

long duration;
int distance;

void setup() {
Serial.begin(115200);

pinMode(trigPin, OUTPUT);
pinMode(echoPin, INPUT);
pinMode(buzzerPin, OUTPUT);

// ปิดเสียง Buzzer เริ่มต้น
digitalWrite(buzzerPin, LOW);
}

void loop() {
// เคลียร์ค่าขา Trig
digitalWrite(trigPin, LOW);
delayMicroseconds(2);

// ส่งคลื่น Ultrasonic ออกไป 10 ไมโครวินาที
digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);

// อ่านค่าระยะเวลาที่คลื่นสะท้อนกลับมา
duration = pulseIn(echoPin, HIGH);

// คำนวณระยะทางเป็นเซนติเมตร
distance = duration * 0.034 / 2;

// แสดงค่าระยะทางใน Serial Monitor เพื่อใช้ปรับจูน
Serial.print("ระยะห่างขยะ: ");
Serial.print(distance);
Serial.println(" cm");

// ตรวจสอบเงื่อนไขว่าขยะเต็มหรือยัง (ต้องมากกว่า 0 เพื่อป้องกันค่าเพี้ยน)
if (distance > 0 && distance <= fullDistance) {
Serial.println("แจ้งเตือน: ถังขยะเต็มแล้ว!");
alertSound(); // เรียกฟังก์ชันส่งเสียงเตือน
} else {
digitalWrite(buzzerPin, LOW); // เงียบเสียงเมื่อขยะยังไม่เต็ม
}

delay(1000); // หน่วงเวลาตรวจเช็คทุกๆ 1 วินาที
}

// ฟังก์ชันสร้างเสียงแจ้งเตือน (ดังเป็นจังหวะ ปี๊บ-ปี๊บ-ปี๊บ)
void alertSound() {
for (int i = 0; i < 3; i++) {
digitalWrite(buzzerPin, HIGH);
delay(200);
digitalWrite(buzzerPin, LOW);
delay(150);
}
delay(1000); // เว้นช่วงก่อนร้องเตือนรอบถัดไป
}

