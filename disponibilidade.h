
#ifndef DISPONIBILIDADE_H
#define DISPONIBILIDADE_H

#define DIAS 7
#define TURNOS 3

typedef struct {
    int id_pai;
    int horarios[DIAS][TURNOS];
} Disponibilidade;

void cadastrarDisponibilidade(Disponibilidade *disponibilidade);

void sugerirHorarios(
    Disponibilidade pai1,
    Disponibilidade pai2
);

void salvarDisponibilidades(Disponibilidade *lista, int quantidade);

Disponibilidade *carregarDisponibilidades(int *quantidade, int *capacidade);

void gerenciarDisponibilidade(
    Disponibilidade **lista,
    int *quantidade,
    int *capacidade
);

void consultarHorariosEmComum(
    Disponibilidade *lista,
    int quantidade
);

#endif
