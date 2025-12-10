#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>
#include "GerenciadorPlantas.h"
#include "planta.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    // Atualiza a tabela quando os dados mudam
    void atualizarTabela(const QList<Planta> &listaPlantas);

    // Preenche o formulário quando clica na tabela (O código que você já tinha)
    void preencherFormulario(const Planta &planta);

private slots:
    // NOVOS SLOTS PARA OS BOTÕES
    void on_btnSalvar_clicked();
    void on_btnNovo_clicked();
    void on_btnExcluir_clicked();

    // Slot para clique na tabela
    void on_tableWidget_cellClicked(int row, int column);

private:
    Ui::MainWindow *ui;
    GerenciadorPlantas *gerenciador;

    // Função auxiliar para configurar o estilo
    void configurarEstilo();
};

#endif // MAINWINDOW_H
