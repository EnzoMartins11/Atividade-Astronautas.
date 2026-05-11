#include <iostream>
#include <string>
#include <vector>
#include "astronauta.h"
#include "voo.h"

using namespace std;

vector<Astronauta> astronautas;
vector<Voo> voos;

int main() {
    string comando;

    while (cin >> comando) {
        if (comando == "fim") {
            break;
        }
        
        if (comando == "CADASTRAR_ASTRONAUTA") {
            string cpf, nome;
            int idade;
            cin >> cpf >> idade;
            getline(cin >> ws, nome); 

            bool jaExiste = false;
            for (int i = 0; i < astronautas.size(); i++) {
                if (astronautas[i].cpf == cpf) {
                    cout << "Erro: Astronauta ja é cadastrado." << endl;
                    jaExiste = true;
                    break;
                }
            }

            if (jaExiste == false) {
                astronautas.push_back(Astronauta(cpf, nome, idade));
                cout << "Astronauta cadastrado com sucesso!" << endl;
            }
        }
        else if (comando == "CADASTRAR_VOO") {
            int codigo;
            cin >> codigo;

            bool jaExiste = false; 
            for (int i = 0; i < voos.size(); i++) {
                if (voos[i].codigo == codigo) {
                    cout << "Erro: Voo ja é cadastrado." << endl;
                    jaExiste = true; 
                    break; 
                } 
            } 

            if (jaExiste == false) {
                voos.push_back(Voo(codigo));
                cout << "Voo cadastrado com sucesso!" << endl;
            } 
        }
        else if (comando == "ADICIONAR_ASTRONAUTA") {
            string cpf;
            int codigo;
            cin >> cpf >> codigo;
            
            int posAstronauta = -1;
            int posVoo = -1;

            for (int i = 0; i < astronautas.size(); i++) {
                if (astronautas[i].cpf == cpf) {
                    posAstronauta = i;
                    break;
                }
            }

            for (int i = 0; i < voos.size(); i++) {
                if (voos[i].codigo == codigo) {
                    posVoo = i; 
                    break; 
                }
            }

            if (posAstronauta == -1) {
                cout << "Erro: Astronauta nao cadastrado." << endl;
                continue;
            }

            if (posVoo == -1) {
                cout << "Erro: Voo nao cadastrado." << endl;
                continue;
            }

            if (voos[posVoo].estado != "planejado") {
                cout << "Erro: Voo nao esta planejado." << endl;
                continue;
            }

            if (astronautas[posAstronauta].vida == false) {
                cout << "Erro: Astronauta esta morto :( ." << endl;
                continue;
            }

            bool jaEsta = false;
            for (int i = 0; i < voos[posVoo].listaCPF.size(); i++) {
                if (voos[posVoo].listaCPF[i] == cpf) {
                    jaEsta = true;
                    break;
                }
            }

            if (jaEsta == true) {
                cout << "Erro: Astronauta ja esta no voo." << endl;
            } else {
                voos[posVoo].listaCPF.push_back(cpf);
                cout << "Astronauta adicionado ao voo." << endl;
            }
        }
        else if (comando == "REMOVER_ASTRONAUTA") {
            string cpf;
            int codigo;
            cin >> cpf >> codigo;

            int posAstronauta = -1;
            int posVoo = -1;

            for (int i = 0; i < astronautas.size(); i++) {
                if (astronautas[i].cpf == cpf) {
                    posAstronauta = i;
                    break;
                }
            }

            for (int i = 0; i < voos.size(); i++) {
                if (voos[i].codigo == codigo) {
                    posVoo = i;
                    break;
                }
            }

            if (posAstronauta == -1) {
                cout << "Erro: Astronauta nao cadastrado." << endl;
                continue;
            }
            if (posVoo == -1) {
                cout << "Erro: Voo nao cadastrado." << endl;
                continue;
            }
            if (voos[posVoo].estado != "planejado") {
                cout << "Erro: Voo nao esta planejado." << endl;
                continue;
            }

            bool removido = false;
            for (int i = 0; i < voos[posVoo].listaCPF.size(); i++) {
                if (voos[posVoo].listaCPF[i] == cpf) {
                    voos[posVoo].listaCPF.erase(voos[posVoo].listaCPF.begin() + i);
                    removido = true;
                    cout << "Astronauta removido do voo." << endl;
                    break;
                }
            }
            if (removido == false) {
                cout << "Erro: Astronauta nao esta no voo." << endl;
            }
        }
        else if (comando == "LANCAR_VOO") {
            int codigo;
            cin >> codigo;
            
            int posVoo = -1;
            for (int i = 0; i < voos.size(); i++) {
                if (voos[i].codigo == codigo) {
                    posVoo = i;
                    break;
                }
            }

            if (posVoo == -1) {
                cout << "Erro: Voo nao cadastrado." << endl;
                continue;
            }
            if (voos[posVoo].estado != "planejado") {
                cout << "Erro: Voo nao esta planejado." << endl;
                continue;
            }
            if (voos[posVoo].listaCPF.size() == 0) {
                cout << "Erro: Voo sem astronautas." << endl;
                continue;
            }

            bool todosValidos = true;
            for (int i = 0; i < voos[posVoo].listaCPF.size(); i++) {
                string cpfAtual = voos[posVoo].listaCPF[i];
                int posA = -1;
                for (int j = 0; j < astronautas.size(); j++) {
                    if (astronautas[j].cpf == cpfAtual) {
                        posA = j;
                        break;
                    }
                }
                
                if (astronautas[posA].vida == false || astronautas[posA].disponibilidade == false) {
                    todosValidos = false;
                    break;
                }
            }

            if (todosValidos == false) {
                cout << "Erro: Nem todos os astronautas estao disponiveis ou vivos." << endl;
            } else {
                voos[posVoo].estado = "em curso";
                for (int i = 0; i < voos[posVoo].listaCPF.size(); i++) {
                    string cpfAtual = voos[posVoo].listaCPF[i];
                    for (int j = 0; j < astronautas.size(); j++) {
                        if (astronautas[j].cpf == cpfAtual) {
                            astronautas[j].disponibilidade = false;
                            break;
                        }
                    }
                }
                cout << "Voo lancado com sucesso." << endl;
            }
        }
        else if (comando == "EXPLODIR_VOO") {
            int codigo;
            cin >> codigo;
            
            int posVoo = -1;
            for (int i = 0; i < voos.size(); i++) {
                if (voos[i].codigo == codigo) {
                    posVoo = i;
                    break;
                }
            }

            if (posVoo == -1) {
                cout << "Erro: Voo nao cadastrado." << endl;
                continue;
            }
            if (voos[posVoo].estado != "em curso") {
                cout << "Erro: Voo nao esta em curso." << endl;
                continue;
            }

            voos[posVoo].estado = "finalizado com explosao";
            for (int i = 0; i < voos[posVoo].listaCPF.size(); i++) {
                string cpfAtual = voos[posVoo].listaCPF[i];
                for (int j = 0; j < astronautas.size(); j++) {
                    if (astronautas[j].cpf == cpfAtual) {
                        astronautas[j].vida = false;
                        astronautas[j].disponibilidade = false;
                        break;
                    }
                }
            }
            cout << "Voo explodiu." << endl;
        }
        else if (comando == "FINALIZAR_VOO") {
            int codigo;
            cin >> codigo;
            
            int posVoo = -1;
            for (int i = 0; i < voos.size(); i++) {
                if (voos[i].codigo == codigo) {
                    posVoo = i;
                    break;
                }
            }

            if (posVoo == -1) {
                cout << "Erro: Voo nao cadastrado." << endl;
                continue;
            }
            if (voos[posVoo].estado != "em curso") {
                cout << "Erro: Voo nao esta em curso." << endl;
                continue;
            }

            voos[posVoo].estado = "finalizado com sucesso";
            for (int i = 0; i < voos[posVoo].listaCPF.size(); i++) {
                string cpfAtual = voos[posVoo].listaCPF[i];
                for (int j = 0; j < astronautas.size(); j++) {
                    if (astronautas[j].cpf == cpfAtual) {
                        astronautas[j].disponibilidade = true;
                        break;
                    }
                }
            }
            cout << "Voo finalizado com sucesso." << endl;
        }
        else if (comando == "LISTAR_VOOS") {
            vector<string> estados;
            estados.push_back("planejado");
            estados.push_back("em curso");
            estados.push_back("finalizado com sucesso");
            estados.push_back("finalizado com explosao");
            
            for (int e = 0; e < estados.size(); e++) {
                cout << "--- Voos " << estados[e] << " ---" << endl;
                for (int v = 0; v < voos.size(); v++) {
                    if (voos[v].estado == estados[e]) {
                        cout << "Codigo: " << voos[v].codigo << endl;
                        cout << "Passageiros: ";
                        for (int p = 0; p < voos[v].listaCPF.size(); p++) {
                            string cpfAtual = voos[v].listaCPF[p];
                            for (int a = 0; a < astronautas.size(); a++) {
                                if (astronautas[a].cpf == cpfAtual) {
                                    cout << astronautas[a].nome << " (" << cpfAtual << ") ";
                                    break;
                                }
                            }
                        }
                        cout << endl;
                    }
                }
            }
        }
        else if (comando == "LISTAR_MORTOS") {
            cout << "--- Astronautas Mortos ---" << endl;
            for (int a = 0; a < astronautas.size(); a++) {
                if (astronautas[a].vida == false) {
                    cout << "CPF: " << astronautas[a].cpf << " | Nome: " << astronautas[a].nome << " | Voos: ";
                    for (int v = 0; v < voos.size(); v++) {
                        if (voos[v].estado != "planejado") { 
                            for (int p = 0; p < voos[v].listaCPF.size(); p++) {
                                if (voos[v].listaCPF[p] == astronautas[a].cpf) {
                                    cout << voos[v].codigo << " ";
                                    break;
                                }
                            }
                        }
                    }
                    cout << endl;
                }
            }
        }
    }

    return 0;
}