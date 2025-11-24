#include "vendas.h"

node *criarProduto()
{
    node *novo_n = (node *)malloc(sizeof(node));
    printf("Digite o codigo: ");
    scanf("%d", &novo_n->p.codigo);
    printf("Digite o nome: ");
    scanf(" %s", novo_n->p.nome);
    printf("Valor de custo: ");
    scanf("%f", &novo_n->p.valor_custo);
    printf("Valor de venda: ");
    scanf("%f", &novo_n->p.valor_venda);
    printf("Quantidade em estoque: ");
    scanf("%f", &novo_n->p.estoque);
    novo_n->esquerda = NULL;
    novo_n->direita = NULL;
    return novo_n;
}

node *inserirProduto(node *raiz, node *novo_n)
{
    if (raiz == NULL)
    {
        return novo_n;
    }
    else
    {
        if (novo_n->p.codigo < raiz->p.codigo)
        {
            raiz->esquerda = inserirProduto(raiz->esquerda, novo_n);
        }
        else if (novo_n->p.codigo > raiz->p.codigo)
        {
            raiz->direita = inserirProduto(raiz->direita, novo_n);
        }
        else if (novo_n->p.codigo == raiz->p.codigo)
        {
            printf("Produto já cadastrado! \n");
            free(novo_n);
        }
    }
    return raiz;
}

node *buscarProduto(node *raiz, int codigo)
{
    if (raiz == NULL)
    {
        return NULL;
    }
    if (raiz->p.codigo == codigo)
        return raiz;

    if (codigo < raiz->p.codigo)
    {
        return buscarProduto(raiz->esquerda, codigo);
    }
    else
    {
        return buscarProduto(raiz->direita, codigo);
    }
}

void atualizarProduto(node *raiz)
{
    int codigo;
    printf("Digite o código do produto que deseja atualizar: ");
    scanf("%d", &codigo);
    if (buscarProduto(raiz, codigo) == NULL)
    {
        printf("Produto não encontrado!\n");
        return;
    }
    else
    {
        node *produto_atualizar = buscarProduto(raiz, codigo);
        printf("Digite o novo valor de custo: ");
        scanf("%f", &produto_atualizar->p.valor_custo);

        printf("Digite o novo valor de venda: ");
        scanf("%f", &produto_atualizar->p.valor_venda);

        printf("Digite o novo estoque: ");
        scanf("%f", &produto_atualizar->p.estoque);

        printf("Produto atualizado!");
    }
}

node *excluirProduto(node *raiz, int codigo)
{
    if (raiz == NULL)
    {
        printf("Produto não encontrado!\n");
        return raiz;
    }

    if (codigo < raiz->p.codigo)
        raiz->esquerda = excluirProduto(raiz->esquerda, codigo);
    else if (codigo > raiz->p.codigo)
        raiz->direita = excluirProduto(raiz->direita, codigo);
    else
    {
        if (raiz->esquerda == NULL)
        {
            node *aux = raiz->direita;
            free(raiz);
            printf("Produto excluido com sucesso!\n");
            return aux;
        }
        else if (raiz->direita == NULL)
        {
            node *aux = raiz->esquerda;
            free(raiz);
            printf("Produto excluido com sucesso!\n");
            return aux;
        }
        node *aux = raiz->direita;
        while (aux->esquerda != NULL)
        {
            aux = aux->esquerda;
        }

        raiz->p = aux->p;
        raiz->direita = excluirProduto(raiz->direita, aux->p.codigo);
    }
    return raiz;
}

void listarProduto(node *raiz, int filtro)
{
    if (raiz == NULL)
        return;

    listarProduto(raiz->esquerda, filtro);

    int imprimir = 0;

    if (filtro == 0)
    {
        imprimir = 1;
    }
    else if (filtro == 1 && raiz->p.estoque > 0)
    {
        imprimir = 1;
    }
    else if (filtro == 2 && raiz->p.estoque <= 0)
    {
        imprimir = 1;
    }

    if (imprimir == 1)
    {
        printf("Código: %d\nNome: %s\nEstoque: %.2f \nPreço Venda: R$ %.2f\nCusto: R$ %.2f\n", raiz->p.codigo, raiz->p.nome, raiz->p.estoque, raiz->p.valor_venda, raiz->p.valor_custo);
        printf("\n");
    }

    listarProduto(raiz->direita, filtro);
}

node *venderProduto(node *raiz)
{
    int codigo, quantidade;
    printf("Digite o código do produto que deseja vender: ");
    scanf("%d", &codigo);
    printf("Digite a quantidade que deseja vender: ");
    scanf("%d", &quantidade);

    node *produto_vender = buscarProduto(raiz, codigo);
    if (produto_vender == NULL)
    {
        printf("Produto não encontrado!\n");
        return raiz;
    }
    if (produto_vender->p.estoque < quantidade)
    {
        printf("Estoque insuficiente!\n");
        return raiz;
    }
    produto_vender->p.estoque -= quantidade;
    float total_venda = quantidade * produto_vender->p.valor_venda;
    printf("Venda realizada com sucesso!\n");
    printf("Produto: %s\nQuantidade vendida: %d\nValor total da venda: %.2f\n", produto_vender->p.nome, quantidade, total_venda);
    return raiz;
}