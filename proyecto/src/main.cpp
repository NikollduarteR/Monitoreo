#include <Arduino.h>

struct PMS7003Data {
  uint16_t pm1_0_cf1;
  uint16_t pm2_5_cf1;
  uint16_t pm10_cf1;
  uint16_t pm1_0_atm;
  uint16_t pm2_5_atm;
  uint16_t pm10_atm;
  uint16_t num_part_03;
  uint16_t num_part_05;
  uint16_t num_part_1;
  uint16_t num_part_25;
  uint16_t num_part_5;
  uint16_t num_part_10;
};

PMS7003Data data;
uint8_t buffer[32];

bool readPMS7003() {
  if (Serial2.available() < 32) return false;

  // Buscar cabecera 0x42 0x4D
  while (Serial2.available() && Serial2.peek() != 0x42) {
    Serial2.read();
  }

  if (Serial2.available() < 32) return false;

  for (int i = 0; i < 32; i++) {
    buffer[i] = Serial2.read();
  }

  // Validar encabezado
  if (buffer[0] != 0x42 || buffer[1] != 0x4D) return false;

  // Checksum
  uint16_t checksum = 0;
  for (int i = 0; i < 30; i++) checksum += buffer[i];
  uint16_t check_code = (buffer[30] << 8) | buffer[31];
  if (checksum != check_code) return false;

  // Parsear datos
  data.pm1_0_cf1  = (buffer[4] << 8) | buffer[5];
  data.pm2_5_cf1  = (buffer[6] << 8) | buffer[7];
  data.pm10_cf1   = (buffer[8] << 8) | buffer[9];
  data.pm1_0_atm  = (buffer[10] << 8) | buffer[11];
  data.pm2_5_atm  = (buffer[12] << 8) | buffer[13];
  data.pm10_atm   = (buffer[14] << 8) | buffer[15];
  data.num_part_03 = (buffer[16] << 8) | buffer[17];
  data.num_part_05 = (buffer[18] << 8) | buffer[19];
  data.num_part_1  = (buffer[20] << 8) | buffer[21];
  data.num_part_25 = (buffer[22] << 8) | buffer[23];
  data.num_part_5  = (buffer[24] << 8) | buffer[25];
  data.num_part_10 = (buffer[26] << 8) | buffer[27];

  return true;
}

void setup() {
  Serial.begin(9600);
  Serial2.begin(9600, SERIAL_8N1, 17, 18);  // RX=17, TX=18
  Serial.println("Iniciando PMS7003...");
}

void loop() {
  if (readPMS7003()) {
    Serial.println("Lectura correcta:");
    Serial.print("PM1.0: "); Serial.print(data.pm1_0_atm); Serial.println(" µg/m³");
    Serial.print("PM2.5: "); Serial.print(data.pm2_5_atm); Serial.println(" µg/m³");
    Serial.print("PM10 : "); Serial.print(data.pm10_atm);  Serial.println(" µg/m³");
    Serial.println("----------------------------");
  } else {
    Serial.println("Esperando datos válidos...");
  }

  delay(2000);
}
