#define LED_ROJO 12
#define LED_AMARILLO 11
#define LED_NARANJA 10
#define LED_AZUL 9
#define LED_BLANCO 8
#define LED_VERDE 7

const byte pinesLED[] = {
  LED_ROJO,
  LED_AMARILLO,
  LED_NARANJA,
  LED_AZUL,
  LED_BLANCO,
  LED_VERDE
};

String coloresLED[] = {
  "rojo",
  "amarillo",
  "naranja",
  "azul",
  "blanco",
  "verde"
};

unsigned long intervalos[] = {
  500, 700, 900, 1100, 1300, 1500
};

unsigned long ultimoCambio[6] = {0};
bool estadosLED[6] = {false};

String colorSeleccionado = "";

void setup() {
  Serial.begin(9600);

  for (byte i = 0; i < 6; i++) {
    pinMode(pinesLED[i], OUTPUT);
    digitalWrite(pinesLED[i], LOW);
  }

  Serial.println("Introduce un color: rojo, amarillo, naranja, azul, blanco, verde o todos");
}

void actualizarLED(byte i) {
  bool seleccionado = colorSeleccionado == coloresLED[i] || colorSeleccionado == "todos";

  if (!seleccionado) {
    estadosLED[i] = false;
    digitalWrite(pinesLED[i], LOW);
    ultimoCambio[i] = millis();
    return;
  }

  unsigned long tiempoActual = millis();

  if (tiempoActual - ultimoCambio[i] >= intervalos[i]) {
    ultimoCambio[i] = tiempoActual;
    estadosLED[i] = !estadosLED[i];

    digitalWrite(pinesLED[i], estadosLED[i] ? HIGH : LOW);
  }
}

void loop() {
  if (Serial.available() > 0) {
    colorSeleccionado = Serial.readString();
    colorSeleccionado.trim();
    colorSeleccionado.toLowerCase();
  }

  for (byte i = 0; i < 6; i++) {
    actualizarLED(i);
  }
}