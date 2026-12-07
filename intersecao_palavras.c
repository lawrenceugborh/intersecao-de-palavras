#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_HASH 101 // Tamanho da tabela hash
#define TAM_PALAVRA 50 // Tamanho máximo de cada palavra

// Estrutura do nó da tabela hash
typedef struct NoHash
{
	char palavra[TAM_PALAVRA];
	struct NoHash *prox;
} NoHash;

// Estrutura da tabela hash
typedef struct
{
	NoHash *tabela[TAM_HASH];
} TabelaHash;

// Estrutura do nó da árvore binária de busca (ABB)
typedef struct NoABB
{
	char palavra[TAM_PALAVRA];
	struct NoABB *esq;
	struct NoABB *dir;
} NoABB;

int totalPalavras = 0;

// Inicializa todas as posições da tabela hash como vazias
void inicializarHash(TabelaHash *hash)
{
	int i;

	for(i = 0; i < TAM_HASH; i++)
	{
		hash->tabela[i] = NULL;
	}
}

// Calcula o índice da palavra somando os valores de seus caracteres
// e aplicando o resto da divisão pelo tamanho da tabela
int funcaoHash(char palavra[])
{
	int soma = 0;
	int i;

	for(i = 0; palavra[i] != '\0'; i++)
	{
		soma += palavra[i];
	}

	return soma % TAM_HASH;
}

// Insere uma palavra na tabela hash
// As colisões são tratadas por meio de listas encadeadas
void inserirHash(TabelaHash *hash, char palavra[])
{
	int indice = funcaoHash(palavra);

	NoHash *novo = (NoHash *)malloc(sizeof(NoHash));

	strcpy(novo->palavra, palavra);
	novo->prox = hash->tabela[indice];

	hash->tabela[indice] = novo;
}

// Busca uma palavra na tabela hash
// Retorna 1 se encontrar e 0 caso contrário
int buscarHash(TabelaHash *hash, char palavra[])
{
	int indice = funcaoHash(palavra);

	NoHash *aux = hash->tabela[indice];

	while(aux != NULL)
	{
		if(strcmp(aux->palavra, palavra) == 0)
		{
			return 1;
		}

		aux = aux->prox;
	}

	return 0;
}

// Cria um novo nó da árvore utilizando alocação dinâmica
NoABB *criarNoABB(char palavra[])
{
	NoABB *novo = (NoABB *)malloc(sizeof(NoABB));

	strcpy(novo->palavra, palavra);

	novo->esq = NULL;
	novo->dir = NULL;

	return novo;
}

// Insere uma palavra na árvore binária de busca
// Palavras menores ficam à esquerda e palavras maiores à direita
NoABB *inserirABB(NoABB *raiz, char palavra[])
{
	if(raiz == NULL)
	{
		totalPalavras++;
		return criarNoABB(palavra);
	}

	if(strcmp(palavra, raiz->palavra) < 0)
	{
		raiz->esq = inserirABB(raiz->esq, palavra);
	}
	else if(strcmp(palavra, raiz->palavra) > 0)
	{
		raiz->dir = inserirABB(raiz->dir, palavra);
	}

	return raiz;
}

// Imprime as palavras em ordem crescente (A - Z)
void imprimirCrescente(NoABB *raiz)
{
	if(raiz != NULL)
	{
		imprimirCrescente(raiz->esq);
		printf("%s\n", raiz->palavra);
		imprimirCrescente(raiz->dir);
	}
}

// Imprime as palavras em ordem decrescente (Z - A)
void imprimirDecrescente(NoABB *raiz)
{
	if(raiz != NULL)
	{
		imprimirDecrescente(raiz->dir);
		printf("%s\n", raiz->palavra);
		imprimirDecrescente(raiz->esq);
	}
}

// Lê o primeiro arquivo TXT e armazena suas palavras na tabela hash
void carregarPrimeiroArquivo(TabelaHash *hash, char nome[])
{
    FILE *arquivo = fopen(nome, "r");

    char linha[500];
    char *palavra;

    if(arquivo == NULL)
    {
        printf("Erro ao abrir arquivo %s\n", nome);
        exit(1);
    }

    while(fgets(linha, sizeof(linha), arquivo) != NULL)
    {
        // Separa a linha em palavras usando espaço e quebra de linha
        palavra = strtok(linha, " \n");

        while(palavra != NULL)
        {
            inserirHash(hash, palavra);
            palavra = strtok(NULL, " \n");
        }
    }

    fclose(arquivo);
}

// Compara as palavras do segundo arquivo com as armazenadas na tabela hash
// As palavras encontradas nos dois arquivos são inseridas na ABB
NoABB *processarSegundoArquivo(TabelaHash *hash, char nome[], NoABB *raiz)
{
    FILE *arquivo = fopen(nome, "r");

    char linha[500];
    char *palavra;

    if(arquivo == NULL)
    {
        printf("Erro ao abrir arquivo %s\n", nome);
        exit(1);
    }

    while(fgets(linha, sizeof(linha), arquivo) != NULL)
    {
        palavra = strtok(linha, " \n");

        while(palavra != NULL)
        {
            // Insere na ABB somente as palavras presentes no primeiro arquivo
            if(buscarHash(hash, palavra))
            {
                raiz = inserirABB(raiz, palavra);
            }

            palavra = strtok(NULL, " \n");
        }
    }

    fclose(arquivo);

    return raiz;
}

int main()
{
	TabelaHash hash;
	NoABB *raiz = NULL;

	char arq1[100];
	char arq2[100];
	char ordem;

	inicializarHash(&hash);

	printf("Digite o nome do primeiro arquivo: ");
	scanf("%s", arq1);

	printf("Digite o nome do segundo arquivo: ");
	scanf("%s", arq2);

	printf("Ordem (C - Crescente / D - Decrescente): ");
	scanf(" %c", &ordem);

	carregarPrimeiroArquivo(&hash, arq1);

	raiz = processarSegundoArquivo(&hash, arq2, raiz);

	printf("PALAVRAS EM COMUM\n");

	if(ordem == 'C' || ordem == 'c')
	{
		imprimirCrescente(raiz);
	}
	else
	{
		imprimirDecrescente(raiz);
	}

	printf("\nTotal de palavras em comum: %d\n", totalPalavras);

	return 0;
}
