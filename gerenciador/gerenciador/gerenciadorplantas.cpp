#include "GerenciadorPlantas.h"
#include <QFile>
#include <QTextStream>
#include <QUuid>
#include <QDebug>

// IMPORTANTE: Adicionar includes para os novos dados (se houver)
#include "manejo.h"

const int CSV_COL_ULTIMA_ADUBACAO = 7; // Próximo campo livre
const int CSV_COL_ULTIMA_PODA = 8;     // Próximo campo livre

GerenciadorPlantas::GerenciadorPlantas(QObject *parent)
    : QObject(parent)
{
    if (!carregarDados())
        qDebug() << "Aviso: arquivo CSV não encontrado. Criando um novo.";
}

GerenciadorPlantas::~GerenciadorPlantas() {
    salvarDados();
}

QString GerenciadorPlantas::gerarNovoId() const {
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

void GerenciadorPlantas::cadastrarOuAtualizar(const Planta &planta) {

    int index = -1;
    for (int i = 0; i < m_listaPlantas.size(); ++i) {
        if (m_listaPlantas[i].id == planta.id) {
            index = i;
            break;
        }
    }

    Planta copia = planta;

    if (index >= 0) {
        m_listaPlantas[index] = copia;
    } else {
        if (copia.id.isEmpty())
            copia.id = gerarNovoId();
        m_listaPlantas.append(copia);
    }

    salvarDados();
    emit dadosAtualizados(m_listaPlantas);
}

void GerenciadorPlantas::deletarPlanta(const QString &id) {

    for (int i = 0; i < m_listaPlantas.size(); ++i) {
        if (m_listaPlantas[i].id == id) {
            m_listaPlantas.removeAt(i);
            salvarDados();
            emit dadosAtualizados(m_listaPlantas);
            return;
        }
    }
}

void GerenciadorPlantas::enviarDetalhes(const QString &id) {

    for (const auto &p : m_listaPlantas) {
        if (p.id == id) {
            emit detalhesPlanta(p);
            return;
        }
    }
}

bool GerenciadorPlantas::carregarDados() {

    QFile arq(m_caminhoArquivo);
    if (!arq.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&arq);
    m_listaPlantas.clear();

    while (!in.atEnd()) {
        QString linha = in.readLine();
        if (linha.trimmed().isEmpty())
            continue;

        QStringList col = linha.split(";");
        // Verifica se há colunas suficientes para os novos campos
        if (col.size() < (CSV_COL_ULTIMA_PODA + 1)) {
             // Se não tiver colunas, preenche com um número menor de colunas (para compatibilidade com arquivos antigos)
            m_listaPlantas.append(plantaDoCsv(col));
        } else {
            m_listaPlantas.append(plantaDoCsv(col));
        }
    }

    emit dadosAtualizados(m_listaPlantas);
    return true;
}

bool GerenciadorPlantas::salvarDados() {

    QFile arq(m_caminhoArquivo);
    if (!arq.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream out(&arq);

    for (const auto &p : m_listaPlantas) {
        QStringList cols = csvDaPlanta(p);
        out << cols.join(";") << "\n";
    }

    return true;
}

Planta GerenciadorPlantas::plantaDoCsv(const QStringList &reg) const {

    Planta p;
    p.id = reg.value(0);
    p.nomeComum = reg.value(1);
    p.especieCientifica = reg.value(2);
    p.localizacao = reg.value(3);
    p.dataPlantio = QDate::fromString(reg.value(4), "dd/MM/yyyy");
    p.statusSaude = reg.value(5);
    p.ultimaRega = QDate::fromString(reg.value(6), "dd/MM/yyyy");

    // Novas colunas (com verificação para evitar crash em CSVs antigos)
    p.ultimaAdubacao = QDate::fromString(reg.value(CSV_COL_ULTIMA_ADUBACAO), "dd/MM/yyyy");
    p.ultimaPoda = QDate::fromString(reg.value(CSV_COL_ULTIMA_PODA), "dd/MM/yyyy");

    // NOTA: O histórico de manutenção (QList<Manejo>) é mais complexo e não será salvo no CSV de forma simples aqui.
    // Para histórico, seria melhor usar JSON, um banco de dados, ou um arquivo CSV separado.

    return p;
}

QStringList GerenciadorPlantas::csvDaPlanta(const Planta &p) const {

    return {
        p.id,
        p.nomeComum,
        p.especieCientifica,
        p.localizacao,
        p.dataPlantio.toString("dd/MM/yyyy"),
        p.statusSaude,
        p.ultimaRega.toString("dd/MM/yyyy"),
        p.ultimaAdubacao.toString("dd/MM/yyyy"), // Novo campo
        p.ultimaPoda.toString("dd/MM/yyyy")       // Novo campo
    };
}
