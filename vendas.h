
#include <stdio.h>
#include <stdlib.h>

struct tproduto
{
    int codigo;
    char nome[70];
    float valor_custo, valor_venda, estoque;
};
typedef struct tproduto produto;

struct tnode
{
    produto p;
    struct tnode *direita, *esquerda;
};
typedef struct tnode node;

node *criarProduto();
node *inserirProduto(node *raiz, node *novo_n);
node *buscarProduto(node *raiz, int codigo);
void atualizarProduto(node *raiz);
node *excluirProduto(node *raiz, int codigo);
void listarProduto(node *raiz, int filtro);
node *venderProduto(node *raiz);
