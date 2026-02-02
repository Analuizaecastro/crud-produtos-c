#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Produto{

	int id;
	char nome[50];
	float preco;
	int quantidade;

}Produto;

void CadastroProdutos(Produto* lista, int* qtd, int* total,int*tamanho)
{  
	
	*tamanho=*qtd+(*total);

	for (int i = *total; i < *tamanho; ++i)
	{
		while(getchar()!='\n');
		lista[i].id=i+1;
		printf("Nome do produto: ");
		fgets(lista[i].nome,50,stdin);
		lista[i].nome[strcspn(lista[i].nome,"\n")]='\0';
		printf("Preco do produto: ");
		scanf("%f",&lista[i].preco);
		printf("quantidade do produto: ");
		scanf("%d",&lista[i].quantidade);
		printf("\n");
		
	}

	*total=	*total+ *qtd;

}

void ListarProduto(Produto* lista,int*tamanho)
{
	
	for (int i = 0; i < *tamanho; ++i)
	{
		printf("ID:%d\nNOME:%s\nPRECO:%.2f\nQUANTIDADE:%d", lista[i].id,
					lista[i].nome,
					lista[i].preco,
					lista[i].quantidade);

		printf("\n");
	}
}

void AtualizarProduto(Produto* lista,int id,int*tamanho)
{	
	float novo_preco;
	int nova_qtd;
	
	if (id < 1 || id > *tamanho)
    {
        printf("ID nao encontrado!\n");
        return;
    }

	else
	{
		printf("Digite o novo preco: ");
		scanf("%f", &novo_preco);

		lista[id-1].preco=novo_preco;

		printf("Digite a novo quantidade: ");
		scanf("%d", &nova_qtd);
		lista[id-1].quantidade=nova_qtd;
	}
}


void RemoverProduto(Produto* lista,int id,int*tamanho,int*qtd)
{
	if (id < 1 || id > *tamanho)
    {
        printf("ID nao encontrado!\n");
        return;
    }
	
	for (int i = id-1; i < *tamanho-1; ++i)
	{
		lista[i]=lista[i+1];
		lista[i].id=i+1;
	}

	(*tamanho)--;
	
}


int main()
{
	Produto* vetor=(Produto*)malloc(1000*(sizeof(Produto)));
	int qtd; 

	int variavel=-1;
	int total_cadastrados=0;
	int tamanho=0;

	while(variavel != 0)
	{

		printf("MENU:\n1 - Cadastrar produto\n2 - Listar produtos\n3 - Atualizar Produto\n4 - Remover produto\n0 - Sair");
		printf("\n");

		scanf("%d",&variavel);

		if (variavel==1)
		{
			printf("Digite a quantidade de produtos que deseja cadastrar:");
			scanf("%d",&qtd);
			CadastroProdutos(vetor,&qtd,&total_cadastrados,&tamanho);
			ListarProduto(vetor,&tamanho);
			
		}

		else if (variavel==2)
		{

			ListarProduto(vetor,&tamanho);
		}

		else if (variavel==3)
		{
			int busca_id;
			printf("Digite a ID do produto que sera alterado:");
			scanf("%d",&busca_id);

			AtualizarProduto(vetor,busca_id,&tamanho);
		}
		else if(variavel==4)
		{
			int remove_id;
			printf("Digite a ID do produto que deseja remover: ");
			scanf("%d",&remove_id);

			RemoverProduto(vetor,remove_id,&tamanho);
			ListarProduto(vetor,&tamanho);
		}

		else if(variavel==0)
		{
			return 0;
		}


	}

	free(vetor);
}

