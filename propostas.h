#ifndef PROPOSTAS_H
#define PROPOSTAS_H

#include "brinquedos.h"

typedef struct {
    int id;
    int id_brinquedo;
    int id_interessado;
    char periodo[50];
    char local[100];
    int situacao;
} Proposta;

void demonstrarInteresse(
    Brinquedo *brinquedos,
    int quantidadeBrinquedos,
    Proposta **propostas,
    int *quantidadePropostas,
    int *capacidadePropostas,
    int idInteressado
);

void consultarPropostas(
    Brinquedo *brinquedos,
    int quantidadeBrinquedos,
    Proposta *propostas,
    int quantidadePropostas,
    int idProprietario
);

void salvarPropostas(Proposta *propostas, int quantidade);

Proposta *carregarPropostas(int *quantidade, int *capacidade);

#endif