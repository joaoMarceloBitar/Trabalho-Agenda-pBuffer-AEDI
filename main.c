#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define B_OP ( * ( int * ) pBuffer ) //                                               || opções                     0 byte
#define NUM_P ( * ( int * ) ( ( char * ) pBuffer + sizeof( int ) ) ) //               || Numero de pessoas          4 byte
#define TMP_INT ( * ( int * ) ( ( char * ) pBuffer + 2 * sizeof( int ) ) )//          || Int para calalcular loop   8 byte
#define NOME_TEMP ( ( char *) pBuffer + 3 * sizeof ( int ) )//                        || String comparacao          12 byte       
#define PESSOAS_INICIO ( ( char * ) pBuffer + 3 * sizeof( int ) + 50 ) //           endereço de onde começa a lista de pessoas
#define TAM_PESSOA ( 50 + sizeof( int ) + 50 )

void *adicionaPessoa( void * pBuffer );
void *removePessoa( void * pBuffer );
void listaPessoa( void * pBuffer );
void buscaPessoa( void * pBuffer );

int main()
{
    void *pBuffer = malloc( 2 * sizeof( int ) );

    B_OP = 0;
    NUM_P = 0;

    while ( 1 )
    {
        printf("========================\n");
        printf("=====AGENDA pBuffer=====\n");
        printf("========================\n");
        printf("1. Adicionar Pessoa\n");
        printf("2. Remover Pessoa\n");
        printf("3. Buscar Pessoa\n");
        printf("4. Listar Pessoas\n");
        printf("5. Sair\n");
        printf("Escolha: ");

        scanf( "%d",( int * ) pBuffer );

        switch ( B_OP )
        {
        case 1:
            pBuffer = adicionaPessoa( pBuffer );
            break;
        case 2:
            pBuffer = removePessoa( pBuffer );
            break;
        case 3:
            buscaPessoa( pBuffer );
            break;
        case 4:
            listaPessoa( pBuffer );
            break;
        case 5:
            free( pBuffer );
            return 0;
        default:
            printf("Opção inválida!\n");
        }
    }
}

void *adicionaPessoa( void * pBuffer )
{
    NUM_P++;

    void *novoBuffer = realloc( pBuffer, 2 * sizeof( int ) + ( NUM_P + 1 ) * TAM_PESSOA );
    if ( !novoBuffer )
    {
        printf("Erro ao alocar memória!\n");
        return pBuffer;
    }
    pBuffer = novoBuffer;

    char *novaPessoa = PESSOAS_INICIO + ( NUM_P - 1 ) * TAM_PESSOA;

    printf("Digite o nome da pessoa: ");
    scanf(" %49[^\n]", novaPessoa);
    getchar();

    printf("Digite a idade da pessoa: ");
    int *idadePtr = ( int * )( novaPessoa + 50 );
    scanf( "%d", idadePtr );
    getchar();

    printf("Digite o email da pessoa: ");
    char * emailPtr = novaPessoa + 50 + sizeof( int );
    scanf(" %49[^\n]", emailPtr );
    getchar();

    printf("Pessoa adicionada com sucesso!\n");

    char *ultimaPessoa = PESSOAS_INICIO + (NUM_P - 1) * TAM_PESSOA;
    printf("NOME: %s\n", ultimaPessoa);
    printf("IDADE: %d\n", *(int *)(ultimaPessoa + 50));
    printf("EMAIL: %s\n", ultimaPessoa + 50 + sizeof(int));

    return pBuffer;
}

void *removePessoa(void *pBuffer)
{
    if ( NUM_P <= 0 )
    {
        printf("Não há pessoas cadastradas\n");
        return pBuffer;
    }

    printf("Digite o nome para buscar: ");
    scanf(" %49[^\n]", NOME_TEMP);
    getchar();

    TMP_INT = 0;
    while ( TMP_INT < NUM_P )
    {
        char *pessoa = PESSOAS_INICIO + TMP_INT * TAM_PESSOA;

        if (strcmp( pessoa, NOME_TEMP ) == 0)
        {
            printf("\n=== Pessoa encontrada ===\n");
            printf("cadastro numero: %d\n", TMP_INT);
            printf("Nome: %s\n", pessoa);
            printf("Idade: %d\n", *(int *)(pessoa + 50));
            printf("Email: %s\n", pessoa + 50 + sizeof(int));

            if (TMP_INT < NUM_P - 1)
            {
                memmove( pessoa, pessoa + TAM_PESSOA, (NUM_P - TMP_INT - 1) * TAM_PESSOA );
            }

            NUM_P--;

            printf("Pessoa removida com sucesso!\n");
            return pBuffer;
        }

        TMP_INT++;
    }

    printf("Pessoa nao encontrada.\n");
    return pBuffer;
}


void listaPessoa(void *pBuffer)
{
    if (NUM_P <= 0)
    {
        printf("Não há pessoas cadastradas\n");
        return;
    }

    TMP_INT = 0;
    while (TMP_INT < NUM_P)
    {
        char *pessoaListada = PESSOAS_INICIO + (TAM_PESSOA * TMP_INT);

        printf("\n--- Pessoa %d ---\n", TMP_INT + 1);
        printf("NOME: %s\n", pessoaListada);
        printf("IDADE: %d\n", *(int *)(pessoaListada + 50));
        printf("EMAIL: %s\n", pessoaListada + 50 + sizeof(int));

        TMP_INT++;
    }
}
void buscaPessoa(void *pBuffer)
{
    if (NUM_P <= 0)
    {
        printf("Não há pessoas cadastradas\n");
        return;
    }

    printf("Digite o nome para buscar: ");
    scanf(" %49[^\n]", NOME_TEMP);
    getchar();

    TMP_INT = 0;
    while (TMP_INT < NUM_P)
    {

        char *nomeBusca = PESSOAS_INICIO + (TAM_PESSOA * TMP_INT);
        if (strcmp(nomeBusca, NOME_TEMP) == 0)
        {
            printf("\n=== Pessoa encontrada ===\n");
            printf("cadastro numero: %d \n", TMP_INT++);
            printf("Nome: %s\n", nomeBusca);
            printf("Idade: %d\n", *(int *)(nomeBusca + 50));
            printf("Email: %s\n", nomeBusca + 50 + sizeof(int));
            return;
        }
        TMP_INT++;
    }
    printf("Pessoa nao encontrada.\n");
}