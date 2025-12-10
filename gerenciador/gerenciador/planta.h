#ifndef PLANTA_H
#define PLANTA_H

#include <QObject>
#include <QString>
#include <QDate>
#include <QList>
#include "manejo.h" // Incluindo a nova classe Manejo

class Planta : public QObject {
    Q_OBJECT

public:
    // Construtor padrão (necessário)
    Planta(QObject *parent = nullptr);

    // Construtor completo para inicialização
    Planta(QString id, QString nome, QString especie, QString local, QDate dataPlantio, QString status, QDate ultimaRega, QDate ultimaAdubacao, QDate ultimaPoda, QObject *parent = nullptr);

    // Dados da Planta
    QString id;
    QString nomeComum;
    QString especieCientifica;
    QString localizacao;
    QDate dataPlantio;
    QString statusSaude;
    QDate ultimaRega;
    // Novos campos resumidos para o formulário principal
    QDate ultimaAdubacao;
    QDate ultimaPoda;

    // Histórico detalhado usando a nova classe Manejo
    QList<Manejo> historicoManutencao;

    // Construtor de cópia e operador de atribuição
    Planta(const Planta& other);
    Planta& operator=(const Planta& other);
};

// **IMPORTANTE:** Registra a classe para uso em Signals & Slots
Q_DECLARE_METATYPE(Planta)

#endif // PLANTA_H
