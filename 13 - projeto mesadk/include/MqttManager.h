//!MqttManager.h
#ifndef MQTTMANAGER_H
#define MQTTMANAGER_H
#include <Arduino.h>

void configurarMQTT();
void conectarMQTT();
void garantirMQTTConectado();
void loopMQTT();

//TODO: criar as funções publicarMensagemNoTopico

void publicarMensagem(const char* topico, const char* mensagem);
void publicarMensagemNoTopico(int indiceTopico, const char* mensagem);

bool mqttEstaConectado();


//TODO: criar o parâmetro do tipo int chamado indiceTopico para as funções abaixo

const char* obterTopicoPublicacao(int indiceTopico);
const char* obterTopicoRecebimento(int indiceTopico);

typedef void (*CallbackMensageMQTT)(const char* topico, const String& mensagem);

void registrarCallbackMensagem(CallbackMensageMQTT callback);
int obterTotalTopicosRecebimento();

#endif