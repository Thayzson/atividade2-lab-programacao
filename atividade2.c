/*
=========================================================
Identificacao do Aluno(a):
Nome 1: Thayson Garcia Reis Santos | Matricula: 20240005205
Nome 2: Mateus Lobato Gonzaga      | Matricula: 20240005312
Curso: Engenharia da Computacao - UFMA
Disciplina: Laboratorio de Programacao
Prof: Rondineli Seba Salomao
=========================================================
*/

#include <stdio.h>
#include <string.h>

// Diretivas exigidas pelo exercicio
#define MAX_REGISTROS 50
#define MAX_LETRAS 30

// Funcao auxiliar (Implementacao de funcao basica - Unidade II)
// Usa "Manipulacao manual de strings" (Unidade II) para remover o '\n' do fgets
void remover_nova_linha(char string[]) {
    int i = 0;
    while (string[i] != '\0') {
        if (string[i] == '\n') {
            string[i] = '\0';
            break;
        }
        i++;
    }
}

int main() {
    // Matriz que funciona como o banco de dados textual (Unidade II)
    char banco_dados[MAX_REGISTROS][MAX_LETRAS];
    
    int opcao, i;
    char nome_temp[MAX_LETRAS];
    char novo_nome[MAX_LETRAS];

    // Inicializa a matriz: primeira posicao de cada linha recebe '\0' para indicar que esta vazia
    for (i = 0; i < MAX_REGISTROS; i++) {
        banco_dados[i][0] = '\0';
    }

    do {
        // Menu de Opcoes (Entrada/Saida simples - Unidade I)
        printf("\n========== SISTEMA CRUD BÁSICO ==========\n");
        printf("1. Incluir\n");
        printf("2. Buscar\n");
        printf("3. Modificar\n");
        printf("4. Apagar\n");
        printf("5. Listar Todos\n");
        printf("0. Sair\n");
        printf("=========================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); // Limpar o buffer do teclado

        // Controle de Fluxo Complexo (Unidade I)
        switch(opcao) {
            
            case 1: // INCLUIR
                printf("\n--- Incluir Registro ---\n");
                printf("Digite o nome: ");
                fgets(nome_temp, MAX_LETRAS, stdin);
                remover_nova_linha(nome_temp);

                // Validacao Obrigatoria: verificar se o nome ja existe na matriz
                int existe = 0;
                for (i = 0; i < MAX_REGISTROS; i++) {
                    if (banco_dados[i][0] != '\0' && strcmp(banco_dados[i], nome_temp) == 0) {
                        existe = 1;
                        break; 
                    }
                }

                if (existe) {
                    printf("Erro: O nome ja existe. Por favor, crie um nome unico.\n");
                } else {
                    // Encontrar a primeira linha vaga para salvar o nome
                    int inseriu = 0;
                    for (i = 0; i < MAX_REGISTROS; i++) {
                        if (banco_dados[i][0] == '\0') {
                            strcpy(banco_dados[i], nome_temp); // Funcao liberada na atividade
                            printf("Sucesso: Nome salvo na posicao (indice) [%d].\n", i);
                            inseriu = 1;
                            break;
                        }
                    }
                    if (inseriu == 0) {
                        printf("Erro: O banco de dados esta cheio!\n");
                    }
                }
                break;

            case 2: // BUSCAR
                printf("\n--- Buscar Registro ---\n");
                printf("Digite o nome para pesquisa: ");
                fgets(nome_temp, MAX_LETRAS, stdin);
                remover_nova_linha(nome_temp);

                // Busca linear na matriz (Percorrimento - Unidade II)
                int encontrou = 0;
                for (i = 0; i < MAX_REGISTROS; i++) {
                    if (banco_dados[i][0] != '\0' && strcmp(banco_dados[i], nome_temp) == 0) {
                        printf("Resultado: Nome encontrado no indice (linha) [%d].\n", i);
                        encontrou = 1;
                        break;
                    }
                }

                if (encontrou == 0) {
                    printf("Nome nao encontrado.\n");
                }
                break;

            case 3: // MODIFICAR
                printf("\n--- Modificar Registro ---\n");
                printf("Digite o nome que deseja alterar: ");
                fgets(nome_temp, MAX_LETRAS, stdin);
                remover_nova_linha(nome_temp);

                int indice_modificar = -1;
                for (i = 0; i < MAX_REGISTROS; i++) {
                    if (banco_dados[i][0] != '\0' && strcmp(banco_dados[i], nome_temp) == 0) {
                        indice_modificar = i;
                        break;
                    }
                }

                if (indice_modificar != -1) {
                    printf("Nome localizado. Digite o novo nome: ");
                    fgets(novo_nome, MAX_LETRAS, stdin);
                    remover_nova_linha(novo_nome);

                    int novo_existe = 0;
                    for (i = 0; i < MAX_REGISTROS; i++) {
                        if (banco_dados[i][0] != '\0' && strcmp(banco_dados[i], novo_nome) == 0) {
                            novo_existe = 1;
                            break;
                        }
                    }

                    if (novo_existe) {
                        printf("Erro: O novo nome digitado ja existe no sistema!\n");
                    } else {
                        strcpy(banco_dados[indice_modificar], novo_nome); 
                        printf("Sucesso: Nome atualizado.\n");
                    }
                } else {
                    printf("Nome nao encontrado para modificacao.\n");
                }
                break;

            case 4: // APAGAR
                printf("\n--- Apagar Registro ---\n");
                printf("Digite o nome que deseja remover: ");
                fgets(nome_temp, MAX_LETRAS, stdin);
                remover_nova_linha(nome_temp);

                int apagou = 0;
                for (i = 0; i < MAX_REGISTROS; i++) {
                    if (banco_dados[i][0] != '\0' && strcmp(banco_dados[i], nome_temp) == 0) {
                        // Manipulacao manual de matriz/string (Unidade II)
                        banco_dados[i][0] = '\0'; 
                        printf("Sucesso: Registro apagado e espaco liberado.\n");
                        apagou = 1;
                        break;
                    }
                }

                if (apagou == 0) {
                    printf("Nome nao encontrado.\n");
                }
                break;

            case 5: // LISTAR TODOS
                printf("\n--- Lista de Todos os Nomes Salvos ---\n");
                int tem_dados = 0;
                for (i = 0; i < MAX_REGISTROS; i++) {
                    if (banco_dados[i][0] != '\0') {
                        printf("[%d] %s\n", i, banco_dados[i]);
                        tem_dados = 1;
                    }
                }
                
                if (tem_dados == 0) {
                    printf("O banco de dados esta vazio no momento.\n");
                }
                break;

            case 0: // SAIR
                printf("\nEncerrando o programa...\n");
                break;

            default:
                printf("\nOpcao invalida. Escolha um numero do menu.\n");
        }

    } while (opcao != 0);

    return 0;
}