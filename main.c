#include <stdio.h>
#include <stdlib.h>
#include "vendas.h"

int main()
{
    node *raiz = NULL;
    int op = 0;
    while (op != 6)
    {
        printf("\n\n1-Cadastrar produto\n2-Atualizar produto\n3-Excluir produto\n4-Venda\n5-Listar Produtos\n6-Sair\n:");
        scanf("%d", &op);
        switch (op)
        {
        case 1:
            raiz = inserirProduto(raiz, criarProduto());
            break;
        case 2:
            atualizarProduto(raiz);
            break;
        case 3:
        {
            int codigo;
            printf("Digite o código do produto que deseja excluir: ");
            scanf("%d", &codigo);
            raiz = excluirProduto(raiz, codigo);
        }
        break;
        case 4:
            raiz = venderProduto(raiz);
            break;
        case 5:
            printf("\n0 - Listar todos os produtos\n1 - Listar produtos disponíveis\n2 - Listar produtos esgotados\n");
            int filtro;
            scanf("%d", &filtro);

            if (filtro < 0 || filtro > 2)
            {
                printf("Opção inválida!\n");
            }
            else
            {
                listarProduto(raiz, filtro);
            }
            break;

        case 6:
            printf("Programa encerrado!\n");
            break;

        default:
            printf("Opção inválida!\n");
            break;
        }
    }
    return 0;
}