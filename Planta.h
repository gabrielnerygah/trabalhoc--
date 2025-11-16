#ifndef PLANTA_H
#define PLANTA_H

#include <iostream>
#include <string>
#include <map>
#include <iomanip>
#include <algorithm>

class Planta {
private:
    std::string id_planta;
    std::string nome_comum;
    std::string nome_cientifico;
    std::string localizacao;
    std::string status_saude;
    
    // Map: Chave (Tipo de Evento) -> Valor (Data AAAA-MM-DD)
    std::map<std::string, std::string> historico_manutencao;

public:
    // Construtor
    Planta(std::string id, std::string nome, std::string cientifico, std::string local, std::string status)
        : id_planta(id), nome_comum(nome), nome_cientifico(cientifico), localizacao(local), status_saude(status) {}

    // Getters
    std::string getId() const { return id_planta; }
    std::string getNomeComum() const { return nome_comum; }
    std::string getLocalizacao() const { return localizacao; }
    std::string getStatusSaude() const { return status_saude; }
    const std::map<std::string, std::string>& getHistorico() const { return historico_manutencao; }

    // Setters / Modificadores
    void setStatusSaude(const std::string& novo_status) { status_saude = novo_status; }
    
    // Adiciona ou atualiza um evento no histórico
    void adicionar_evento_manutencao(const std::string& tipo_evento, const std::string& data) {
        historico_manutencao[tipo_evento] = data;
    }

    // Exibição Detalhada com Estética
    void exibir_detalhes() const {
        std::cout << "\n======================================================\n";
        std::cout << "🌿 DETALHES DA PLANTA: " << nome_comum << " (ID: " << id_planta << ")\n";
        std::cout << "======================================================\n";
        
        std::cout << std::left << std::setw(20) << "Nome Científico:" << nome_cientifico << "\n";
        std::cout << std::left << std::setw(20) << "Localização:" << localizacao << "\n";
        std::cout << std::left << std::setw(20) << "Status de Saúde:" << status_saude << "\n";
        
        std::cout << "\n--- HISTÓRICO DE MANUTENÇÃO ---\n";
        if (historico_manutencao.empty()) {
            std::cout << "Nenhum evento registrado.\n";
        } else {
            for (const auto& par : historico_manutencao) {
                std::cout << std::left << std::setw(20) << par.first << par.second << "\n";
            }
        }
        std::cout << "------------------------------\n";
    }
};

#endif // PLANTA_H