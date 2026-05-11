#include <string>
#include <vector>
using namespace std;

class Voo {
public:
    int codigo;
    vector<string> listaCPF;
    string estado;


    Voo(int c) {
        codigo = c;
        estado = "planejado"; 
    }
};