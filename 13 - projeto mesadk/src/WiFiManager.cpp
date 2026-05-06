//!WiFiManager.cpp
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "WiFiManager.h"
#include "secrets.h"
#include <WiFiClient.h>
#include "DebugManager.h"

bool wifiEstaConectado()
{
    return WiFi.status() == WL_CONNECTED;
}

void conectarWiFi()
{
  debugInfo("===========================");
  debugInfo("Iniciando conexão WiFi...");
  debugInfo("===========================");

  //CONFIGURA O ESP32 COMO STATION, OU SEJA
  //ELE VAI SE CONECTAR A UM ROTEADOR EXISTE.
  WiFi.mode(WIFI_STA);
  
  //Inicia a conexão com SSID e senha
  WiFi.begin(WIFI_SSID, WIFI_SENHA);

  debugInfo("conectando");

  int tentativasWiFi = 0;
  const int maxTentativasWIFI = 30;

  //Aguarda a conexão por até 30 tentativas
  while(WiFi.status() != WL_CONNECTED && tentativasWiFi < maxTentativasWIFI)
  {
    delay(500);
    debugInfoSemLinha(".");
    tentativasWiFi++;
  }

  debugInfo("");

    if(WiFi.status() == WL_CONNECTED)
    {
      debugInfo("WiFi conectado com sucesso!");
      debugInfoSemLinha("[INFO] Endereço IP: ");
      debugInfoSemLinha(WiFi.localIP().toString());
      debugInfoSemLinha("\n\r");
    }
    else
    {
      debugErro("Falha ao conectar no WiFi.");
      debugErro("Verifique SSID, senha e sinal de rede.");
    }
}

void garantirWiFiConectado()
{
  if(WiFi.status() != WL_CONNECTED)
  {
    debugErro("WiFi desconectado, Tentando reconectar...");
    conectarWiFi();
  }

  if(WiFi.status() != WL_CONNECTED)
  {
    debugErro("Não foi possível reconectar ao WiFi.");
  }
}