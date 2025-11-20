#include <iostream>
#include <string>  // propicia o uso do getline na leitura do string
#include <conio.h>
#include <locale.h>
#include <stdlib.h>
#include <limits> // para poder usar a função "numeric_limits" na função limpabuffer()
using namespace std;


// ==== Definição da Struct ====
struct Filme {
    string titulo;
    string genero;
    int duracaoMin;
    float precoIngresso;
    int ingressosVendidos;
};

// ==== Protótipos das funções ====
void selecionaOpcao(char &op);
void cadastrarFilme(Filme &f);
float calcularArrecadacao(Filme f);
float calcularArrecadacao(Filme filmes[], int n); // de todos os filmes
void exibirFilme(const Filme &f);
int indiceMaiorArrecadacao(Filme filmes[], int n);
void limpabuffer();


int main()
{
    setlocale(LC_ALL, "Portuguese");

    char opcao;
    const int MAX = 10;
    Filme movies[MAX]; // vetor de struct de nome movies, com capacidade para adicinar MAX (10) filmes.
    int qtd = 0;

    selecionaOpcao(opcao);

    while (toupper(opcao) != 'X')
    {
        system("cls");

        switch (opcao)
        {
        case '1':
            cout << "----------- CADASTRAR NOVO FILME -----------\n";
            // Chame a função de cadastro aqui
            if(qtd < MAX){
                cadastrarFilme(movies[qtd]);
                qtd++;
            }else{
                cout << "Número máximo de filmes cadastrados atingido.";
            }
            break;

        case '2':
            cout << "----------- LISTA DE FILMES -----------\n";
            // Liste todos os filmes aqui
            for(int i=0; i<qtd; i++){
                exibirFilme(movies[i]);
            }
            break;

        case '3':
            cout << "----------- MAIOR ARRECADAÇÃO -----------\n";
            // Mostre o filme de maior arrecadação
            cout << "Filme com maior arrecadação:" << endl;
            cout << "---------------------------------------\n";
            exibirFilme(movies[indiceMaiorArrecadacao(movies, qtd)]);
            break;

        case '4':
            cout << "----------- ARRECADAÇÃO TOTAL -----------\n";
            // Calcule a arrecadação total (sobrecarga)
            for(int i=0; i<qtd; i++){
                exibirFilme(movies[i]);
            }
            cout << "Total geral R$ " << calcularArrecadacao(movies, qtd);
            break;

        default:
            cout << "Opção inválida! Tente novamente.\n";
            break;
        }

        cout << "\nPressione qualquer tecla para retornar ao [MENU].";
        getch();
        selecionaOpcao(opcao);
    }

    cout << "\nFim do programa.\n";
    getch();
    return 0;
}

// ==== A partir daqui, implemente as funções pedidas ====

// Mostra menu e lê tecla
void selecionaOpcao(char &op) {
    system("cls");
    cout << "================ CINEMA MENU ================\n"
         << " [1] Cadastrar novo filme\n"
         << " [2] Listar todos os filmes\n"
         << " [3] Mostrar filme com maior arrecadação\n"
         << " [4] Mostrar arrecadação total\n"
         << "---------------------------------------------\n"
         << " [x] Pressione qualquer outra tecla para sair\n"
         << "=============================================\n>";
    op = getch();
    system("cls");
}

void limpabuffer(){
    //após entrar com o número, para não sobrar no buffer a quebra de linha e entrar na string
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
}

void cadastrarFilme(Filme &f){
    cout << "Título: ";
    getline( cin , f.titulo);
    cout << "Gênero: ";
    cin >> f.genero;
    cout << "Duração (min): ";
    cin >> f.duracaoMin;
    limpabuffer();
    cout << "Preço do ingresso: ";
    cin >> f.precoIngresso;
    limpabuffer();
    cout << "Ingressos vendidos: ";
    cin >> f.ingressosVendidos;
    limpabuffer();
    cout << "\nFilme cadastrado com sucesso!\n";
}

float calcularArrecadacao(Filme f){
    return f.precoIngresso*f.ingressosVendidos;
}

float calcularArrecadacao(Filme filmes[], int n){
    float soma=0.0;
    for(int i = 0; i < n; i++){
        soma += calcularArrecadacao(filmes[i]);
    }
    return soma;
}

void exibirFilme(const Filme &f){
    cout << "---------------------------------------\n";
    cout << "Título: " << f.titulo << endl;
    cout << "Gênero: " << f.genero << endl;
    cout << "Duração (min): " << f.duracaoMin << endl;
    cout << "Preço do ingresso: " << f.precoIngresso << endl;
    cout << "Ingressos vendidos: " << f.ingressosVendidos << endl;
    cout << "Arrecadação: " << calcularArrecadacao(f) << endl;
    cout << "---------------------------------------\n";
}

int indiceMaiorArrecadacao(Filme filmes[], int n){
    int indice = 0;
    float maior_valor = calcularArrecadacao(filmes[0]);
    for(int i = 1; i < n; i++){
        if(calcularArrecadacao(filmes[i]) > maior_valor){
            maior_valor = calcularArrecadacao(filmes[i]);
            indice = i;
        }
    }
    return indice;
}
