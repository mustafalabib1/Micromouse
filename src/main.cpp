#include <Arduino.h>
#include "BluetoothSerial.h"
// #include "motors.h"
#include "DistanceController.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

BluetoothSerial SerialBT;

void setup()
{
  Serial.begin(9600);
  SerialBT.begin("Micromouse"); // Bluetooth device name
  Serial.println("The device started, now you can pair it with bluetooth!");
  DistanceControllerInit();
}

void loop()
{
  if (SerialBT.available())
  {
    String command = SerialBT.readString();
    if (command.startsWith("KP"))
    {
      KP = command.substring(2).toFloat();
      SerialBT.print("KP set to: ");
      SerialBT.println(KP);
      return;
    }
    else if (command.startsWith("KI"))
    {
      KI = command.substring(2).toFloat();
      SerialBT.print("KI set to: ");
      SerialBT.println(KI);
      return;
    }
    else if (command.startsWith("KD"))
    {
      KD = command.substring(2).toFloat();
      SerialBT.print("KD set to: ");
      SerialBT.println(KD);
      return;
    }
    else
    {
      float distance = command.toFloat();
      moveDistance(distance, 200);
    }
  }
}
