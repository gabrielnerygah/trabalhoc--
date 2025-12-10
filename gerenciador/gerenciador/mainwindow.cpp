#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>
#include <QDate>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Configura o visual bonito
    configurarEstilo();

    // Inicializa o gerenciador
    gerenciador = new GerenciadorPlantas(this);

    // Conexões (Signals & Slots)
    connect(gerenciador, &GerenciadorPlantas::dadosAtualizados,
            this, &MainWindow::atualizarTabela);

    connect(gerenciador, &GerenciadorPlantas::detalhesPlanta,
            this, &MainWindow::preencherFormulario);

    // Conecta o clique na tabela para carregar detalhes
    connect(ui->tableWidget, &QTableWidget::cellClicked,
            this, &MainWindow::on_tableWidget_cellClicked);

    // Carrega dados iniciais
    gerenciador->carregarDados();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// --- ESTILIZAÇÃO E DESIGN ---
void MainWindow::configurarEstilo() {
    // Tema Escuro Moderno com detalhes em Verde (Natureza)
    QString estilo = R"(
        QMainWindow {
            background-color: #1e1e1e;
            color: #ffffff;
        }
        QLabel {
            color: #e0e0e0;
            font-size: 14px;
        }
        QLineEdit, QDateEdit {
            background-color: #2d2d30;
            border: 1px solid #3e3e42;
            border-radius: 5px;
            color: #ffffff;
            padding: 5px;
            font-size: 14px;
        }
        QLineEdit:focus, QDateEdit:focus {
            border: 1px solid #4CAF50; /* Verde ao focar */
        }
        QTableWidget {
            background-color: #252526;
            gridline-color: #3e3e42;
            color: #ffffff;
            border: none;
        }
        QHeaderView::section {
            background-color: #333337;
            color: #ffffff;
            padding: 5px;
            border: 1px solid #3e3e42;
        }
        QPushButton {
            background-color: #007acc;
            color: white;
            border-radius: 5px;
            padding: 8px 15px;
            font-weight: bold;
            font-size: 14px;
        }
        QPushButton:hover {
            background-color: #0098ff;
        }
        QPushButton#btnSalvar {
            background-color: #388E3C; /* Verde escuro */
        }
        QPushButton#btnSalvar:hover {
            background-color: #4CAF50; /* Verde claro */
        }
        QPushButton#btnExcluir {
            background-color: #d32f2f; /* Vermelho */
        }
        QPushButton#btnExcluir:hover {
            background-color: #f44336;
        }
        QGroupBox {
            border: 1px solid #4CAF50;
            margin-top: 10px;
            border-radius: 5px;
            font-weight: bold;
            color: #4CAF50;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 5px;
        }
    )";
    this->setStyleSheet(estilo);

    // Tentar definir ícone (Você precisa ter um arquivo icon.png na pasta do projeto ou recurso)
    // setWindowIcon(QIcon(":/images/icon.png"));
}

// --- LÓGICA DE INTERFACE ---

void MainWindow::atualizarTabela(const QList<Planta> &lista)
{
    ui->tableWidget->setRowCount(0); // Limpa tabela
    ui->tableWidget->setRowCount(lista.size());

    int linha = 0;
    for (const auto &p : lista) {
        ui->tableWidget->setItem(linha, 0, new QTableWidgetItem(p.id));
        ui->tableWidget->setItem(linha, 1, new QTableWidgetItem(p.nomeComum));
        ui->tableWidget->setItem(linha, 2, new QTableWidgetItem(p.localizacao));
        ui->tableWidget->setItem(linha, 3, new QTableWidgetItem(p.statusSaude));
        linha++;
    }
}

// SEU CÓDIGO ANTERIOR (Modificado para funcionar com o novo UI)
void MainWindow::preencherFormulario(const Planta &planta)
{
    ui->idLineEdit->setText(planta.id);
    ui->nomeComumLineEdit->setText(planta.nomeComum);
    ui->especieCientificaLineEdit->setText(planta.especieCientifica);
    ui->localizacaoLineEdit->setText(planta.localizacao);
    ui->statusSaudeLineEdit->setText(planta.statusSaude);

    // Datas (Verifica se é válida, senão usa data atual)
    ui->dataPlantioDateEdit->setDate(planta.dataPlantio.isValid() ? planta.dataPlantio : QDate::currentDate());
    ui->ultimaRegaDateEdit->setDate(planta.ultimaRega.isValid() ? planta.ultimaRega : QDate::currentDate());
    ui->ultimaAdubacaoDateEdit->setDate(planta.ultimaAdubacao.isValid() ? planta.ultimaAdubacao : QDate::currentDate());
    ui->ultimaPodaDateEdit->setDate(planta.ultimaPoda.isValid() ? planta.ultimaPoda : QDate::currentDate());
}

// --- BOTÕES E AÇÕES ---

// 1. Limpar campos para nova planta
void MainWindow::on_btnNovo_clicked()
{
    ui->idLineEdit->clear(); // ID vazio indica nova planta
    ui->nomeComumLineEdit->clear();
    ui->especieCientificaLineEdit->clear();
    ui->localizacaoLineEdit->clear();
    ui->statusSaudeLineEdit->clear();

    // Reseta datas para hoje
    QDate hoje = QDate::currentDate();
    ui->dataPlantioDateEdit->setDate(hoje);
    ui->ultimaRegaDateEdit->setDate(hoje);
    ui->ultimaAdubacaoDateEdit->setDate(hoje);
    ui->ultimaPodaDateEdit->setDate(hoje);

    ui->nomeComumLineEdit->setFocus(); // Põe o cursor no nome
}

// 2. Salvar (Criar ou Atualizar)
void MainWindow::on_btnSalvar_clicked()
{
    // Validação Simples
    if(ui->nomeComumLineEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Aviso", "O campo Nome Comum é obrigatório!");
        return;
    }

    // Coleta dados do formulário
    Planta p;
    p.id = ui->idLineEdit->text(); // Se tiver ID, atualiza. Se vazio, cria novo.
    p.nomeComum = ui->nomeComumLineEdit->text();
    p.especieCientifica = ui->especieCientificaLineEdit->text();
    p.localizacao = ui->localizacaoLineEdit->text();
    p.statusSaude = ui->statusSaudeLineEdit->text();

    p.dataPlantio = ui->dataPlantioDateEdit->date();
    p.ultimaRega = ui->ultimaRegaDateEdit->date();
    p.ultimaAdubacao = ui->ultimaAdubacaoDateEdit->date();
    p.ultimaPoda = ui->ultimaPodaDateEdit->date();

    // Envia para o gerenciador
    gerenciador->cadastrarOuAtualizar(p);

    QMessageBox::information(this, "Sucesso", "Planta salva com sucesso!");

    // Se era nova (ID vazio), limpar para próxima inserção (opcional)
    if(p.id.isEmpty()) {
        on_btnNovo_clicked();
    }
}

// 3. Excluir
void MainWindow::on_btnExcluir_clicked()
{
    QString id = ui->idLineEdit->text();

    if (id.isEmpty()) {
        QMessageBox::warning(this, "Aviso", "Selecione uma planta na tabela para excluir.");
        return;
    }

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirmar Exclusão",
                                  "Tem certeza que deseja excluir esta planta?",
                                  QMessageBox::Yes|QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        gerenciador->deletarPlanta(id);
        on_btnNovo_clicked(); // Limpa o formulário
    }
}

// 4. Clique na Tabela
void MainWindow::on_tableWidget_cellClicked(int row, int column)
{
    // Pega o ID da coluna 0 da linha clicada
    QString id = ui->tableWidget->item(row, 0)->text();
    gerenciador->enviarDetalhes(id);
}
