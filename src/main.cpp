#include <Arduino.h>

const int PINO_BOTAO = 11;
const int PINO_LED = 13;

const unsigned long DEBOUNCE_MS = 50;
const unsigned long TEMPO_LED_MS = 5000;

int leituraAnterior = HIGH;
int estadoBotao = HIGH;
unsigned long ultimaMudanca = 0;

void setup()
{
    pinMode(PINO_BOTAO, INPUT_PULLUP);
    pinMode(PINO_LED, OUTPUT);

    digitalWrite(PINO_LED, LOW);
}

void loop()
{
    int leitura = digitalRead(PINO_BOTAO);

    if (leitura != leituraAnterior)
    {
        ultimaMudanca = millis();
    }

    if (millis() - ultimaMudanca > DEBOUNCE_MS)
    {
        if (leitura != estadoBotao)
        {
            estadoBotao = leitura;

            // Com INPUT_PULLUP:
            // LOW = botão pressionado
            if (estadoBotao == LOW)
            {
                digitalWrite(PINO_LED, HIGH);

                delay(TEMPO_LED_MS);

                digitalWrite(PINO_LED, LOW);
            }
        }
    }

    leituraAnterior = leitura;
}