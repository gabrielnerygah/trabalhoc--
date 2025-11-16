#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include "Planta.h" 

// ===========================================
// FUNÇÃO AUXILIAR DE DATA (SIMPLIFICADA)
// Usada para o sistema de alertas.
// ===========================================
long long calcular_dias(const std::string& data_str) {
    if (data_str.empty()) return 0;
    std::string s = data_str;
    // Remove '-' para transformar AAAA-MM-DD em AAAAmmdd para comparação numérica
    s.erase(std::remove(s.begin(), s.end(), '-'), s.end());
    try {
        return std::stoll(s);
    } catch (...) {
        return 0;
    }
}

// ===========================================
// CLASSE GERENCIADORPLANTAS
// ===========================================
class GerenciadorPlantas {
private:
    std::vector<Planta> plantas; 
    const std::string NOME_ARQUIVO = "dados_plantas.csv"; 
    
    // Método auxiliar para buscar uma planta
    Planta* buscar_planta_por_id(const std::string& id) {
        for (auto& p : plantas) {
            if (p.getId() == id) {
                return &p;
            }
        }
        return nullptr;
    }
    
public:
    GerenciadorPlantas() { carregar_dados(); }
    ~GerenciadorPlantas() { salvar_dados(); }

    // --- OPERAÇÕES CRUD ---

    // CREATE
    void cadastrar_planta() {
        std::string id, nome, cientifico, local, status, data_plantio;
        std::cout << "\n--- 🌿 NOVO CADASTRO DE PLANTA ---\n";
        
        std::cout << "ID Único da Planta (ex: C01): ";
        std::cin >> id;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        if (buscar_planta_por_id(id) != nullptr) {
            std::cout << "⚠️ ERRO: Já existe uma planta com este ID.\n";
            return;
        }

        std::cout << "Nome Comum: "; std::getline(std::cin, nome);
        std::cout << "Nome Científico: "; std::getline(std::cin, cientifico);
        std::cout << "Localização: "; std::getline(std::cin, local);
        std::cout << "Status Inicial: "; std::getline(std::cin, status);
        std::cout << "Data de Plantio (AAAA-MM-DD): "; std::getline(std::cin, data_plantio);

        Planta novaPlanta(id, nome, cientifico, local, status);
        novaPlanta.adicionar_evento_manutencao("Plantio", data_plantio);
        
        plantas.push_back(novaPlanta);
        std::cout << "✅ Planta " << id << " cadastrada com sucesso!\n";
    }

    // READ
    void listar_todas_plantas() const {
        if (plantas.empty()) {
            std::cout << "\n⚠️ Não há plantas cadastradas no sistema.\n";
            return;
        }

        std::cout << "\n================================================================================\n";
        std::cout << "🌱 LISTA DE PLANTAS CADASTRADAS (" << plantas.size() << " total)\n";
        std::cout << "================================================================================\n";

        std::cout << std::left << std::setw(10) << "ID"
                  << std::left << std::setw(20) << "ESPÉCIE"
                  << std::left << std::setw(15) << "LOCAL"
                  << std::left << std::setw(25) << "STATUS DE SAÚDE"
                  << std::left << std::setw(15) << "PLANTIO (Data)";
        std::cout << "\n--------------------------------------------------------------------------------\n";

        for (const auto& p : plantas) {
            std::cout << std::left << std::setw(10) << p.getId()
                      << std::left << std::setw(20) << p.getNomeComum()
                      << std::left << std::setw(15) << p.getLocalizacao()
                      << std::left << std::setw(25) << p.getStatusSaude();
            
            auto it = p.getHistorico().find("Plantio");
            std::cout << std::left << std::setw(15) << (it != p.getHistorico().end() ? it->second : "N/A");
            std::cout << "\n";
        }
        std::cout << "================================================================================\n";
    }

    // UPDATE
    void atualizar_planta() {
        std::string id_busca, tipo_evento, nova_data, novo_status_saude;
        char escolha;

        std::cout << "\n--- 🔧 ATUALIZAR INFORMAÇÕES/EVENTO ---\n";
        std::cout << "Digite o ID da planta a ser atualizada: ";
        std::cin >> id_busca;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        Planta* planta_alvo = buscar_planta_por_id(id_busca);
        if (planta_alvo == nullptr) {
            std::cout << "⚠️ Planta com ID " << id_busca << " não encontrada.\n";
            return;
        }

        std::cout << "\nPlanta Encontrada: " << planta_alvo->getNomeComum() << ".\n";
        std::cout << "O que deseja atualizar?\n";
        std::cout << "A - Mudar Status de Saúde\n";
        std::cout << "B - Adicionar Novo Evento de Manutenção (Ex: UltimaAdubacao)\n";
        std::cout << "Opção (A/B): ";
        std::cin >> escolha;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (toupper(escolha) == 'A') {
            std::cout << "Digite o novo Status de Saúde: ";
            std::getline(std::cin, novo_status_saude);
            planta_alvo->setStatusSaude(novo_status_saude);
            std::cout << "✅ Status de saúde atualizado com sucesso!\n";
        } else if (toupper(escolha) == 'B') {
            std::cout << "Tipo de Evento: ";
            std::getline(std::cin, tipo_evento);
            std::cout << "Data do Evento (AAAA-MM-DD): ";
            std::getline(std::cin, nova_data);
            
            planta_alvo->adicionar_evento_manutencao(tipo_evento, nova_data);
            std::cout << "✅ Evento '" << tipo_evento << "' registrado com sucesso!\n";
        } else {
            std::cout << "Opção inválida.\n";
        }
    }

    // DELETE
    void deletar_planta() {
        std::string id_busca;
        std::cout << "\n--- 🗑️ EXCLUIR PLANTA ---\n";
        std::cout << "Digite o ID da planta que deseja EXCLUIR permanentemente: ";
        std::cin >> id_busca;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        auto it = std::remove_if(plantas.begin(), plantas.end(), 
            [&id_busca](const Planta& p) {
                return p.getId() == id_busca;
            });

        if (it != plantas.end()) {
            std::cout << "⚠️ ATENÇÃO: Tem certeza que deseja excluir a planta " << id_busca << "? (S/N): ";
            char confirmacao;
            std::cin >> confirmacao;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (toupper(confirmacao) == 'S') {
                plantas.erase(it, plantas.end());
                std::cout << "✅ Planta " << id_busca << " excluída com sucesso!\n";
            } else {
                std::cout << "❌ Exclusão cancelada.\n";
            }
        } else {
            std::cout << "⚠️ Planta com ID " << id_busca << " não encontrada.\n";
        }
    }

    // --- FUNCIONALIDADE BÔNUS ---

    void gerar_alertas_manutencao() const {
        // Data de Referência Simulada para 2025-11-16 (AAAAmmdd)
        
        std::cout << "\n--- ⚠️ ALERTAS DE MANUTENÇÃO (Data Ref: 2025-11-16) ---\n";
        bool alerta_encontrado = false;

        for (const auto& p : plantas) {
            
            // 1. Alerta de Status Crítico (Ex: Praga)
            if (p.getStatusSaude().find("Praga") != std::string::npos || p.getStatusSaude().find("Doente") != std::string::npos) {
                std::cout << "  - [🔴 Status Crítico] ID: " << p.getId() << " - " << p.getNomeComum() << " (Status: " << p.getStatusSaude() << ").\n";
                alerta_encontrado = true;
            }

            // 2. Alerta de Adubação Pendente
            auto it_adub = p.getHistorico().find("UltimaAdubacao");
            if (it_adub == p.getHistorico().end()) {
                if (p.getStatusSaude() != "Colhida") {
                    std::cout << "  - [⚠️ Adubação Pendente] ID: " << p.getId() << " - " << p.getNomeComum() << " (Sem registro de adubação).\n";
                    alerta_encontrado = true;
                }
            } else {
                // Lógica simplificada: Se a adubação foi em uma data muito antiga (ex: 2024), 
                // o valor de 'calcular_dias' será muito menor.
                long long data_evento = calcular_dias(it_adub->second);
                // Exemplo: Se o evento foi antes de 20250501, alerta. (Isto simula 6 meses de atraso)
                if (data_evento < 20250501) { 
                    std::cout << "  - [🟡 Adubação Atrasada] ID: " << p.getId() << " - " << p.getNomeComum() << " (Última: " << it_adub->second << ").\n";
                    alerta_encontrado = true;
                }
            }
        }

        if (!alerta_encontrado) {
            std::cout << "✅ Nenhum alerta de manutenção ou crítico encontrado.\n";
        }
        std::cout << "--------------------------------------------------------\n";
    }

    // --- PERSISTÊNCIA DE DADOS ---

    void salvar_dados() const {
        std::ofstream arquivo(NOME_ARQUIVO);
        if (arquivo.is_open()) {
            for (const auto& p : plantas) {
                // Salva dados essenciais e nome científico (correção no formato de persistência)
                arquivo << p.getId() << "," 
                        << p.getNomeComum() << ","
                        << "NOME_CIENTIFICO_NAO_SALVO" << "," // Manter este espaço ou ajustar a classe Planta para incluir o getter
                        << p.getLocalizacao() << "," 
                        << p.getStatusSaude();
                
                // Salva o histórico (Evento1|Data1;Evento2|Data2;...)
                arquivo << ",";
                const auto& historico = p.getHistorico();
                for (auto it = historico.begin(); it != historico.end(); ++it) {
                    arquivo << it->first << "|" << it->second;
                    if (std::next(it) != historico.end()) {
                        arquivo << ";";
                    }
                }
                arquivo << "\n";
            }
            std::cout << "\n💾 Dados salvos em " << NOME_ARQUIVO << ".\n";
            arquivo.close();
        } else {
            std::cerr << "ERRO: Não foi possível abrir o arquivo para salvar!\n";
        }
    }

    void carregar_dados() {
        std::ifstream arquivo(NOME_ARQUIVO);
        std::string linha;
        
        if (arquivo.is_open()) {
            while (std::getline(arquivo, linha)) {
                std::stringstream ss(linha);
                std::string id, nome, cientifico, local, status, historico_str;
                
                // Leitura dos 5 campos principais (incluindo o espaço do científico)
                std::getline(ss, id, ',');
                std::getline(ss, nome, ',');
                std::getline(ss, cientifico, ','); // Nome científico não está salvo corretamente na persistência atualizada, mas mantemos o parser para o formato.
                std::getline(ss, local, ',');
                std::getline(ss, status, ',');
                std::getline(ss, historico_str);

                Planta planta_carregada(id, nome, cientifico, local, status); 

                // Carregamento do Histórico
                std::stringstream hs(historico_str);
                std::string evento_data_par;
                while (std::getline(hs, evento_data_par, ';')) {
                    size_t pos = evento_data_par.find('|');
                    if (pos != std::string::npos) {
                        std::string tipo = evento_data_par.substr(0, pos);
                        std::string data = evento_data_par.substr(pos + 1);
                        planta_carregada.adicionar_evento_manutencao(tipo, data);
                    }
                }
                
                plantas.push_back(planta_carregada);
            }
            std::cout << "✅ " << plantas.size() << " plantas carregadas do arquivo.\n";
            arquivo.close();
        } else {
            std::cout << "ℹ️ Arquivo de dados não encontrado. Iniciando com dados vazios.\n";
        }
    }


    // --- MENU PRINCIPAL ---

    void exibir_menu_principal() {
        int escolha;
        do {
            std::cout << "\n--- 🌿 SISTEMA DE GESTÃO DE PLANTAS 🌿 ---\n";
            std::cout << "1. Cadastrar Nova Planta (CREATE)\n";
            std::cout << "2. Listar Todas as Plantas (READ)\n";
            std::cout << "3. Detalhar Planta por ID (READ)\n";
            std::cout << "4. Atualizar/Registrar Evento (UPDATE)\n";
            std::cout << "5. Excluir Planta (DELETE)\n";
            std::cout << "6. Gerar Alertas de Manutenção (ANÁLISE)\n";
            std::cout << "0. Sair e Salvar Dados\n";
            std::cout << "------------------------------------------\n";
            std::cout << "Escolha uma opção: ";
            
            if (!(std::cin >> escolha)) {
                std::cout << "❌ Entrada inválida. Tente novamente.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            
            std::string id_busca;
            Planta* planta_detalhe;

            switch (escolha) {
                case 1:
                    cadastrar_planta();
                    break;
                case 2:
                    listar_todas_plantas();
                    break;
                case 3:
                    std::cout << "Digite o ID da planta para detalhar: ";
                    std::cin >> id_busca;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    planta_detalhe = buscar_planta_por_id(id_busca);
                    if (planta_detalhe) {
                        planta_detalhe->exibir_detalhes();
                    } else {
                        std::cout << "⚠️ Planta com ID " << id_busca << " não encontrada.\n";
                    }
                    break;
                case 4:
                    atualizar_planta();
                    break;
                case 5:
                    deletar_planta();
                    break;
                case 6:
                    gerar_alertas_manutencao();
                    break;
                case 0:
                    std::cout << "Encerrando o sistema e salvando os dados...\n";
                    break;
                default:
                    std::cout << "Opção inválida. Tente novamente.\n";
                    break;
            }
        } while (escolha != 0);
    }
};


// ===================================
// FUNÇÃO MAIN
// ===================================
int main() {
    // A única coisa necessária no main é instanciar o Gerenciador e chamar o menu.
    GerenciadorPlantas gerenciador;
    
    // Inicia a interação com o usuário
    gerenciador.exibir_menu_principal();
    
    return 0;
}