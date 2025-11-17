/*
Trabalho feito por:
Pedro Melo Arruda
Arthur Rocha De Barros


*/



#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <list>
#include <string>
#include <iomanip> 

using namespace std;

class Produto { // atributos da classe
    string nome;
    string categoria;
    double preco;
    int estoque;
public: //construtor
    Produto(string n, string c, double p, int e)
        : nome(n), categoria(c), preco(p), estoque(e) {}

//metodos para conseguir cada atributo
    string get_nome() const { return nome; }
    string get_categoria() const { return categoria; }
    double get_preco() const { return preco; }
    int get_estoque() const { return estoque; }
    void set_estoque(int e) { estoque = e; }
};

vector<Produto> produtos; // vetor com todos os produtos
set<string> categorias; // set com cada tipo de categoria
map<string, int> contagem_por_categoria; // map com quantos produtos tem em cada categoria
map<string, double> valor_por_categoria; // map com o valor dos produtos que estão em cada categoria
list<string> historico_vendas; // lista com o historico de vendas

void adicionar_produto(string nome, string categoria, double preco, int qtd) { //recebe os atributos para criar uma insatancia nova da classe produto
    produtos.push_back(Produto(nome, categoria, preco, qtd)); // cria a instancia produto e coloca ela no veot produtos
    categorias.insert(categoria); // insere no set de categorias a categoria do produto adicionado
    contagem_por_categoria[categoria]++; // aumenta o map com as categorias
    valor_por_categoria[categoria] += preco * qtd; // aumenta o map com o valor de cada categoria de acordo com a quantidade adicionada do produto novo
    historico_vendas.push_back(
    "ENTRADA → Produto: " + nome +
    " | Quantidade: " + to_string(qtd)
);


    cout << "Produto \"" << nome << "\" adicionado com sucesso.\n"; 
}

Produto* buscar_produto(string nome) { // busca linear no vetor produtos
    for (auto& p : produtos) {
        if (p.get_nome() == nome) {
            return &p;
        }
    }
    return nullptr;
}

void listar_produtos_categoria(string categoria) { // mostra todos os produtos em uma categoria especifica- se houver.
    cout << "\nProdutos da categoria \"" << categoria << "\":\n";
    bool encontrado = false;
    for (const auto& p : produtos) {
        if (p.get_categoria() == categoria) {
            cout << " - " << p.get_nome() 
                 << " | Preço: R$" << fixed << setprecision(2) << p.get_preco()
                 << " | Estoque: " << p.get_estoque() << "\n";
            encontrado = true;
        }
    }
    if (!encontrado)
        cout << "Nenhum produto encontrado nesta categoria.\n";
}

double calcular_valor_total_inventario() {
    double total = 0;
    for (const auto& p : produtos) {
        total += p.get_preco() * p.get_estoque();
    }
    return total;
}

void registrar_venda(string nome, int qtd) {
    Produto* p = buscar_produto(nome);
    if (p == nullptr) {
        cout << "Produto não encontrado.\n";
        return;
    }

    if (p->get_estoque() < qtd) {
        cout << "Estoque insuficiente para vender " << qtd << " unidades.\n";
        return;
    }

    p->set_estoque(p->get_estoque() - qtd);
    valor_por_categoria[p->get_categoria()] -= p->get_preco() * qtd;
    historico_vendas.push_back(
    "VENDA → Produto: " + p->get_nome() +
    " | Quantidade: " + to_string(qtd)
);

    cout << "Venda registrada: " << qtd << "x " << p->get_nome() << "\n";
}

void listar_historico_vendas() {
    cout << "\nHistórico de Vendas:\n";
    if (historico_vendas.empty()) {
        cout << "Nenhuma venda registrada.\n";
        return;
    }
    for (const auto& item : historico_vendas) {
        cout << " - " << item << "\n";
    }
}

void mostrar_resumo_categorias() {
    cout << "\nResumo por categoria:\n";
    for (const auto& cat : categorias) {
        cout << "Categoria: " << cat
             << " | Produtos: " << contagem_por_categoria[cat]
             << " | Valor total: R$" << fixed << setprecision(2) << valor_por_categoria[cat]
             << "\n";
    }
}

int main() {
    adicionar_produto("Camisa", "Vestuário", 79.90, 10);
    adicionar_produto("Calça", "Vestuário", 129.90, 5);
    adicionar_produto("Notebook", "Eletrônicos", 3500.00, 2);
    adicionar_produto("Mouse", "Eletrônicos", 120.00, 8);

    listar_produtos_categoria("Vestuário");

    cout << "\nValor total do inventário: R$"
         << fixed << setprecision(2) << calcular_valor_total_inventario() << "\n";

    registrar_venda("Camisa", 3);
    registrar_venda("Notebook", 1);

    listar_historico_vendas();
    mostrar_resumo_categorias();

    cout << "\nValor total após vendas: R$"
         << fixed << setprecision(2) << calcular_valor_total_inventario() << "\n";


    
    
    return 0;
}