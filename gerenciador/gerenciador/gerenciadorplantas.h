#ifndef GERENCIADORPLANTAS_H
#define GERENCIADORPLANTAS_H

#include <QObject>
#include <QList>
#include "Planta.h"

class GerenciadorPlantas : public QObject {
    Q_OBJECT
public:
    explicit GerenciadorPlantas(QObject *parent = nullptr);
    ~GerenciadorPlantas();

    bool carregarDados();
    bool salvarDados();

public slots:
    void cadastrarOuAtualizar(const Planta &planta);
    void deletarPlanta(const QString &id);
    void enviarDetalhes(const QString &id);

signals:
    void dadosAtualizados(const QList<Planta> &lista);
    void detalhesPlanta(const Planta &planta);
    void erroPersistencia(const QString &msg);

private:
    QList<Planta> m_listaPlantas;

    QString gerarNovoId() const;
    QString m_caminhoArquivo = "plantas.csv";

    // conversões CSV
    Planta plantaDoCsv(const QStringList &reg) const;
    QStringList csvDaPlanta(const Planta &p) const;
};

#endif
