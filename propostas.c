#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "propostas.h"
#include "historico.h"


void demonstrarInteresse(
    Brinquedo *brinquedos,
    int quantidadeBrinquedos,
    Proposta **propostas,
    int *quantidadePropostas,
    int *capacidadePropostas,
    int idInteressado
) {
    int idBuscado;
    int encontrado = -1;

    printf("\n--- DEMONSTRAR INTERESSE ---\n");
    printf("Digite o ID do brinquedo: ");
    scanf("%d", &idBuscado);
    getchar();

    // Procurar o brinquedo
    for (int i = 0; i < quantidadeBrinquedos; i++) {
        if (brinquedos[i].id == idBuscado) {
            encontrado = i;
            break;
        }
    }

    if (encontrado == -1) {
        printf("Brinquedo nao encontrado!\n");
        return;
    }

    // Verificar disponibilidade
    if (brinquedos[encontrado].situacao != 0) {
        printf("Brinquedo nao esta disponivel!\n");
        return;
    }

    // Impedir interesse no proprio brinquedo
    if (brinquedos[encontrado].id_pai == idInteressado) {
        printf("Voce nao pode demonstrar interesse no proprio brinquedo!\n");
        return;
    }

    // Aumentar o vetor, se necessario
    if (*quantidadePropostas == *capacidadePropostas) {

        int novaCapacidade;

        if (*capacidadePropostas == 0) {
            novaCapacidade = 2;
        } else {
            novaCapacidade = *capacidadePropostas * 2;
        }

        Proposta *temp = realloc(
            *propostas,
            novaCapacidade * sizeof(Proposta)
        );

        if (temp == NULL) {
            printf("Erro ao alocar memoria!\n");
            return;
        }

        *propostas = temp;
        *capacidadePropostas = novaCapacidade;
    }

    // Criar a proposta
    Proposta nova;

    nova.id = *quantidadePropostas + 1;
    nova.id_brinquedo = idBuscado;
    nova.id_interessado = idInteressado;
    nova.situacao = 0;

    printf("Informe o periodo desejado: ");
    fgets(nova.periodo, 50, stdin);
    nova.periodo[strcspn(nova.periodo, "\n")] = '\0';

    printf("Informe o local de retirada: ");
    fgets(nova.local, 100, stdin);
    nova.local[strcspn(nova.local, "\n")] = '\0';

    // Guardar a proposta
    (*propostas)[*quantidadePropostas] = nova;
    (*quantidadePropostas)++;

    salvarPropostas(*propostas, *quantidadePropostas);

    registrarHistorico("Nova proposta de interesse registrada.");

    printf("\nProposta registrada com sucesso!\n");
}



void consultarPropostas(
    Brinquedo *brinquedos,
    int quantidadeBrinquedos,
    Proposta *propostas,
    int quantidadePropostas,
    int idProprietario
) {
    int encontrou = 0;

    printf("\n--- PROPOSTAS RECEBIDAS ---\n");

    for (int i = 0; i < quantidadePropostas; i++) {

        for (int j = 0; j < quantidadeBrinquedos; j++) {

            if (brinquedos[j].id == propostas[i].id_brinquedo &&
                brinquedos[j].id_pai == idProprietario &&
                propostas[i].situacao == 0) {

                printf("\nID da proposta: %d\n", propostas[i].id);
                printf("ID do brinquedo: %d\n", propostas[i].id_brinquedo);
                printf("Pai interessado: %d\n", propostas[i].id_interessado);
                printf("Periodo sugerido: %s\n", propostas[i].periodo);
                printf("Local sugerido: %s\n", propostas[i].local);

                encontrou = 1;
            }
        }
    }

    if (encontrou == 0) {
        printf("Voce nao possui propostas pendentes.\n");
        return;
    }

    int idEscolhido;

    printf("\nDigite o ID da proposta que deseja analisar (0 para voltar): ");
    scanf("%d", &idEscolhido);
    getchar();

    if (idEscolhido == 0) {
        return;
    }

    int posicao = -1;

    for (int i = 0; i < quantidadePropostas; i++) {

        if (propostas[i].id == idEscolhido &&
            propostas[i].situacao == 0) {

            for (int j = 0; j < quantidadeBrinquedos; j++) {

                if (brinquedos[j].id == propostas[i].id_brinquedo &&
                    brinquedos[j].id_pai == idProprietario) {

                    posicao = i;
                    break;
                }
            }
        }
    }

    if (posicao == -1) {
        printf("Proposta invalida ou nao encontrada.\n");
        return;
    }

    int opcao;

    printf("\n1 - Aceitar proposta\n");
    printf("2 - Recusar proposta\n");
    printf("3 - Ajustar periodo e local\n");
    printf("Opcao: ");
    scanf("%d", &opcao);
    getchar();

    if (opcao == 1) {
        propostas[posicao].situacao = 1;
        brinquedos[indiceBrinquedo].situacao = 2;

        // Rejeitar outras propostas para o mesmo brinquedo
        for (int i = 0; i < quantidadePropostas; i++) {

            if (i != posicao &&
                propostas[i].id_brinquedo == propostas[posicao].id_brinquedo &&
                propostas[i].situacao == 0) {

                propostas[i].situacao = 2;
        }
    }
        salvarBrinquedos(brinquedos, quantidadeBrinquedos);

        printf("Proposta aceita!\n");

    } else if (opcao == 2) {

        propostas[posicao].situacao = 2;
        printf("Proposta recusada!\n");

    } else if (opcao == 3) {

        printf("Novo periodo: ");
        fgets(propostas[posicao].periodo, 50, stdin);
        propostas[posicao].periodo[
            strcspn(propostas[posicao].periodo, "\n")
        ] = '\0';

        printf("Novo local: ");
        fgets(propostas[posicao].local, 100, stdin);
        propostas[posicao].local[
            strcspn(propostas[posicao].local, "\n")
        ] = '\0';

        printf("Proposta atualizada!\n");

    } else {
        printf("Opcao invalida!\n");
        return;
    }

    registrarHistorico("Proposta analisada pelo proprietario.");

    salvarPropostas(propostas, quantidadePropostas);
}

void salvarPropostas(Proposta *propostas, int quantidade) {

    FILE *arquivo = fopen("propostas.txt", "w");

    if (arquivo == NULL) {
        printf("Erro ao salvar propostas!\n");
        return;
    }

    for (int i = 0; i < quantidade; i++) {

        fprintf(arquivo, "%d;%d;%d;%s;%s;%d\n",
            propostas[i].id,
            propostas[i].id_brinquedo,
            propostas[i].id_interessado,
            propostas[i].periodo,
            propostas[i].local,
            propostas[i].situacao
        );
    }

    fclose(arquivo);

    printf("Propostas salvas com sucesso!\n");
}



Proposta *carregarPropostas(int *quantidade, int *capacidade) {

    FILE *arquivo = fopen("propostas.txt", "r");

    *quantidade = 0;
    *capacidade = 2;

    Proposta *propostas = malloc(*capacidade * sizeof(Proposta));

    if (propostas == NULL) {
        printf("Erro ao alocar memoria!\n");
        return NULL;
    }

    // Se o arquivo ainda nao existir, retorna vetor vazio
    if (arquivo == NULL) {
        return propostas;
    }

    char linha[300];

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {

        // Verificar se precisamos aumentar o vetor
        if (*quantidade == *capacidade) {

            *capacidade *= 2;

            Proposta *temp = realloc(
                propostas,
                *capacidade * sizeof(Proposta)
            );

            if (temp == NULL) {
                free(propostas);
                fclose(arquivo);
                return NULL;
            }

            propostas = temp;
        }

        Proposta nova;

        int resultado = sscanf(
            linha,
            "%d;%d;%d;%49[^;];%99[^;];%d",
            &nova.id,
            &nova.id_brinquedo,
            &nova.id_interessado,
            nova.periodo,
            nova.local,
            &nova.situacao
        );

        if (resultado == 6) {
            propostas[*quantidade] = nova;
            (*quantidade)++;
        }
    }

    fclose(arquivo);

    return propostas;
}