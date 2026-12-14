#include <stdlib.h>
#include <stdio.h>
#include "disponibilidade.h"

void cadastrarDisponibilidade(Disponibilidade *disponibilidade) {

    char *dias[DIAS] = {
        "Segunda-feira",
        "Terca-feira",
        "Quarta-feira",
        "Quinta-feira",
        "Sexta-feira",
        "Sabado",
        "Domingo"
    };

    char *turnos[TURNOS] = {
        "Manha",
        "Tarde",
        "Noite"
    };

    printf("\n--- CADASTRO DE DISPONIBILIDADE ---\n");

    printf("Digite o ID do pai: ");
    scanf("%d", &disponibilidade->id_pai);

    for (int i = 0; i < DIAS; i++) {

        printf("\n%s:\n", dias[i]);

        for (int j = 0; j < TURNOS; j++) {

            printf("Disponivel na %s? (1 - Sim / 0 - Nao): ",
                   turnos[j]);

            scanf("%d", &disponibilidade->horarios[i][j]);

            while (disponibilidade->horarios[i][j] != 0 &&
                   disponibilidade->horarios[i][j] != 1) {

                printf("Digite apenas 1 ou 0: ");

                scanf("%d", &disponibilidade->horarios[i][j]);
            }
        }
    }

    printf("\nDisponibilidade cadastrada com sucesso!\n");
}


void sugerirHorarios(Disponibilidade pai1, Disponibilidade pai2) {

    char *dias[DIAS] = {
        "Segunda-feira",
        "Terca-feira",
        "Quarta-feira",
        "Quinta-feira",
        "Sexta-feira",
        "Sabado",
        "Domingo"
    };

    char *turnos[TURNOS] = {
        "Manha",
        "Tarde",
        "Noite"
    };

    int encontrou = 0;

    printf("\n--- HORARIOS EM COMUM ---\n");

    for (int i = 0; i < DIAS; i++) {

        for (int j = 0; j < TURNOS; j++) {

            if (pai1.horarios[i][j] == 1 &&
                pai2.horarios[i][j] == 1) {

                printf("%s - %s\n", dias[i], turnos[j]);

                encontrou = 1;
            }
        }
    }

    if (encontrou == 0) {
        printf("Nao existe horario em comum.\n");
    }
}

void salvarDisponibilidades(Disponibilidade *lista, int quantidade) {

    FILE *arquivo = fopen("disponibilidade.txt", "w");

    if (arquivo == NULL) {
        printf("Erro ao salvar disponibilidades!\n");
        return;
    }

    for (int i = 0; i < quantidade; i++) {

        fprintf(arquivo, "%d\n", lista[i].id_pai);

        for (int j = 0; j < DIAS; j++) {
            for (int k = 0; k < TURNOS; k++) {

                fprintf(arquivo, "%d\n", lista[i].horarios[j][k]);

            }
        }
    }

    fclose(arquivo);
}


Disponibilidade *carregarDisponibilidades(int *quantidade, int *capacidade) {

    FILE *arquivo = fopen("disponibilidade.txt", "r");

    *quantidade = 0;
    *capacidade = 2;

    Disponibilidade *lista = malloc(*capacidade * sizeof(Disponibilidade));

    if (lista == NULL) {
        printf("Erro de memoria!\n");
        return NULL;
    }

    if (arquivo == NULL) {
        return lista;
    }

    while (1) {

        Disponibilidade nova;

        if (fscanf(arquivo, "%d", &nova.id_pai) != 1) {
            break;
        }

        int leituraCompleta = 1;

        for (int i = 0; i < DIAS; i++) {
            for (int j = 0; j < TURNOS; j++) {

                if (fscanf(arquivo, "%d", &nova.horarios[i][j]) != 1) {
                    leituraCompleta = 0;
                    break;
                }
            }

            if (leituraCompleta == 0) {
                break;
            }
        }

        if (leituraCompleta == 0) {
            break;
        }

        if (*quantidade == *capacidade) {

            *capacidade *= 2;

            Disponibilidade *temp = realloc(
                lista,
                *capacidade * sizeof(Disponibilidade)
            );

            if (temp == NULL) {
                free(lista);
                fclose(arquivo);
                return NULL;
            }

            lista = temp;
        }

        lista[*quantidade] = nova;
        (*quantidade)++;
    }

    fclose(arquivo);

    return lista;
}


void gerenciarDisponibilidade(
    Disponibilidade **lista,
    int *quantidade,
    int *capacidade
) {

    Disponibilidade nova;

    // Cadastrar os 21 horarios
    cadastrarDisponibilidade(&nova);

    // Verificar se esse pai ja possui cadastro
    int posicao = -1;

    for (int i = 0; i < *quantidade; i++) {

        if ((*lista)[i].id_pai == nova.id_pai) {
            posicao = i;
            break;
        }
    }

    // Se ja existe, atualizar
    if (posicao != -1) {

        (*lista)[posicao] = nova;

        printf("\nDisponibilidade atualizada!\n");

    } else {

        // Se nao existe, aumentar o vetor se necessario
        if (*quantidade == *capacidade) {

            *capacidade *= 2;

            Disponibilidade *temp = realloc(
                *lista,
                *capacidade * sizeof(Disponibilidade)
            );

            if (temp == NULL) {
                printf("Erro ao alocar memoria!\n");
                return;
            }

            *lista = temp;
        }

        // Adicionar novo cadastro
        (*lista)[*quantidade] = nova;

        (*quantidade)++;

        printf("\nNova disponibilidade cadastrada!\n");
    }

    // Salvar todos os cadastros no arquivo
    salvarDisponibilidades(*lista, *quantidade);
}



void consultarHorariosEmComum(
    Disponibilidade *lista,
    int quantidade
) {

    int idPai1, idPai2;
    int posicao1 = -1;
    int posicao2 = -1;

    printf("\n--- CONSULTAR HORARIOS EM COMUM ---\n");

    printf("Digite o ID do primeiro pai: ");
    scanf("%d", &idPai1);

    printf("Digite o ID do segundo pai: ");
    scanf("%d", &idPai2);

    if (idPai1 == idPai2) {
        printf("Informe dois pais diferentes!\n");
        return;
    }

    // Procurar os dois pais
    for (int i = 0; i < quantidade; i++) {

        if (lista[i].id_pai == idPai1) {
            posicao1 = i;
        }

        if (lista[i].id_pai == idPai2) {
            posicao2 = i;
        }
    }

    if (posicao1 == -1 || posicao2 == -1) {
        printf("Disponibilidade de um ou ambos os pais nao encontrada!\n");
        return;
    }

    // Comparar as duas matrizes
    sugerirHorarios(lista[posicao1], lista[posicao2]);
}