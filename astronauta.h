#include <string>
using namespace std;

class Astronauta {
public: 
    string cpf;
    string nome;
    int idade;
    bool vida;
    bool disponibilidade;
    
    // Construtor
    Astronauta(string c, string n, int i) {
        cpf = c;
        nome = n;
        idade = i;
        vida = true;
        disponibilidade = true;
    }
};