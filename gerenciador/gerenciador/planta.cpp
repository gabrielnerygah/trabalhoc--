#include "Planta.h"
#include "manejo.h" // Se Manejo tiver histórico, precisaremos deste

// Construtor Padrão
Planta::Planta(QObject *parent) : QObject(parent) {
    ultimaAdubacao = QDate(); // Inicialização segura
    ultimaPoda = QDate();
}

// Construtor Completo
Planta::Planta(QString id, QString nome, QString especie, QString local, QDate dataPlantio, QString status, QDate ultimaRega, QDate ultimaAdubacao, QDate ultimaPoda, QObject *parent)
    : QObject(parent),
    id(id),
    nomeComum(nome),
    especieCientifica(especie),
    localizacao(local),
    dataPlantio(dataPlantio),
    statusSaude(status),
    ultimaRega(ultimaRega),
    ultimaAdubacao(ultimaAdubacao),
    ultimaPoda(ultimaPoda)
{}

// Construtor de Cópia
Planta::Planta(const Planta& other)
    : QObject(other.parent()),
    id(other.id),
    nomeComum(other.nomeComum),
    especieCientifica(other.especieCientifica),
    localizacao(other.localizacao),
    dataPlantio(other.dataPlantio),
    statusSaude(other.statusSaude),
    ultimaRega(other.ultimaRega),
    ultimaAdubacao(other.ultimaAdubacao), // Novo campo
    ultimaPoda(other.ultimaPoda),         // Novo campo
    historicoManutencao(other.historicoManutencao)
{}

// Operador de Atribuição
Planta& Planta::operator=(const Planta& other) {
    if (this != &other) {
        id = other.id;
        nomeComum = other.nomeComum;
        especieCientifica = other.especieCientifica;
        localizacao = other.localizacao;
        dataPlantio = other.dataPlantio;
        statusSaude = other.statusSaude;
        ultimaRega = other.ultimaRega;
        ultimaAdubacao = other.ultimaAdubacao; // Novo campo
        ultimaPoda = other.ultimaPoda;         // Novo campo
        historicoManutencao = other.historicoManutencao;
    }
    return *this;
}
