#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

struct cliente{
string nome;
string endereco;
string cep;
string telefone;
double orcamento;
};
string paraMinusculo(string texto){
    transform(texto.begin(), texto.end(), texto.begin(), ::tolower);
return texto;
}
int main (){
    int opcao;
    vector<cliente> lista_geral;

    while(true){
    cout<< "=================================="<<endl;
    cout<<"========Sistema de gestão========="<<endl;
    cout<< "1. Cadastar novo cliente"<<endl;
    cout<< "2. Consultar Relatorio Profissional"<<endl;
    cout<< "3. Busca Inteligente"<<endl;
    cout<< "0. Sair"<< endl;
    cout<< "ESCOLHA: ";
    cin >> opcao;

    if (cin.fail()){
    cin.clear(); cin.ignore(1000, '\n');
    continue;
    }


    if (opcao==0) 
    break;
    
    if (opcao==1){
    cliente c; //criaçao de um espaco para as variaveis
    cin.ignore();
    cout<< "Nome: "; getline(cin, c.nome);
    cout<< "Tel : "; getline(cin, c.telefone);
    cout<< "Cep: ";  getline (cin, c.cep);
    cout<< "Endereco: ";  getline (cin, c.endereco);
    cout<< "Orcamento" ; cin>> c.orcamento;

    ofstream arquivo("clientes.csv", ios::app);
    if(arquivo.is_open()){
        arquivo<<c.nome<<";"<<c.telefone<<";"<<c.cep<<";"<<c.endereco<<";"<<c.orcamento<<endl;
       arquivo.close();
        cout<<"Arquivo salvo com sucesso";
    }
    }
else if (opcao==2){
   ifstream leitura("clientes.csv");
   if(leitura.is_open()){
   lista_geral.clear();
string nome,tel,end,cep,valor_t;
while (getline(leitura, nome, ';')){
    getline(leitura, tel, ';');
    getline(leitura,cep,';');
    getline(leitura,end, ';');
    getline(leitura,valor_t );

    try{
        lista_geral.push_back ({nome,end,cep,tel,stod(valor_t)});
    }catch(...) {continue;}
}
leitura.close();
    
cout<<'\n' << left << setw(5) << "ID"<< setw(20) << "Nome" << setw(15) << "Telefone" << "Orcamento"<<endl;
cout<<string(50, '-')<<endl;

double total = 0;
for ( int i =0 ;i < lista_geral.size(); i++){
    cout<<left<<setw(5)<<i
    <<setw (20) <<lista_geral[i].nome.substr(0,18)
    <<setw(15) <<lista_geral[i].telefone
    <<"R$" <<fixed<<setprecision(2) <<lista_geral[i].orcamento<<endl;
    total+= lista_geral[i].orcamento;
}
cout<<string(50,'-')<< endl;
cout<<"Total em orcamento: R$" << fixed << setprecision(2) << total<< endl;
cout<< "Media por cliente: R$" << (lista_geral.empty() ? 0: total / lista_geral.size()) <<endl;
   }
}
else if (opcao==3) {
    cin.ignore();
    string busca;
    cout<< "Digite o nome dele: ";
    getline(cin,busca);
    
    string buscaMin= paraMinusculo(busca);
    bool achou (false);

    cout<< "==== Resultados da Busca : ";
    for(auto&c : lista_geral){
        if (paraMinusculo(c.nome).find(buscaMin) != string::npos){
            cout<< ">>" << c.nome << "|" << c.telefone << "| R$ " << c.orcamento << endl;
            achou=true;
        }
    }
    if (!achou)cout << "Nenhum cliente encontrado.\n";
}
    }

return 0;

}
      
        
    



