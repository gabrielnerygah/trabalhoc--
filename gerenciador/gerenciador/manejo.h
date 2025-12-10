#ifndef MANEJO_H
#define MANEJO_H

#include <QObject>
#include <QDate>
#include <QString>

class Manejo : public QObject {
    Q_OBJECT

public:
    explicit Manejo(QObject *parent = nullptr) : QObject(parent) {}

    Manejo(QString tipo, QDate data, QString detalhes, QObject *parent = nullptr)
        : QObject(parent), tipoManejo(tipo), data(data), detalhes(detalhes) {}

    // Dados do Manejo
    QString tipoManejo; // Ex: "Rega", "Adubação", "Poda", "Medicação"
    QDate data;
    QString detalhes;

    // Construtor de Cópia
    Manejo(const Manejo& other)
        : QObject(other.parent()),
        tipoManejo(other.tipoManejo),
        data(other.data),
        detalhes(other.detalhes) {}

    // Operador de Atribuição
    Manejo& operator=(const Manejo& other) {
        if (this != &other) {
            tipoManejo = other.tipoManejo;
            data = other.data;
            detalhes = other.detalhes;
        }
        return *this;
    }
};

Q_DECLARE_METATYPE(Manejo)

#endif // MANEJO_H
