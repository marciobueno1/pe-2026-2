#include <stdio.h>

#define TAM_CONTAS 50
#define TAM_OPERACOES 10000

struct Conta {
    int id;
    char cliente[40];
    double saldo;
    double limite;
};

struct Operacao {
    int id;
    int idConta;
    char tipo; // {‘D’, ‘S’, ‘T’}
    double valor;
};

int main() {
    return 0;
}

int buscaId(struct Conta v[], int tam, int id)  {
    for (int i = 0; i < tam; i += 1) {
        if (v[i].id == id) {
            return i;
        }
    }
    return -1;
}

void filtrarOperacoesPorConta(
    struct Operacao vOper[], int tamOper, struct Operacao vOperFiltr[], int *tamOperFiltr, int idConta
) {
    *tamOperFiltr = 0;
    for (int i = 0; i < tamOper; i += 1) {
        if (vOper[i].idConta == idConta) {
            vOperFiltr[*tamOperFiltr] = vOper[i];
            *tamOperFiltr += 1;
        }
    }
}

char *nomeOperacao(char op) {
    if (op == 'D') {
        return "Depósito";
    } else if (op == 'S') {
        return "Saque";
    } else if (op == 'T') {
        return "Transferência";
    } else {
        return "Desconhecida";
    }
}

void formatarValor(double *valor, char *sufixo) {
    if (*valor < 0.0) {
        *valor = -(*valor);
        *sufixo = 'D';
    } else {
        *sufixo = 'C';
    }
}

void extrato(struct Conta vContas[], int tamConta, struct Operacao vOp[], int *tamOp, int idConta) {
    struct Operacao oper[TAM_OPERACOES];
    double saldo = 0.0, valorFormat, saldoFormat;
    char sufixoValor, sufixoSaldo;
    int tamOper, nUltOper = 5;
    int pos = buscaId(vContas, tamConta, idConta);
    if (pos == -1) {
        printf("Conta não cadastrada! Não é possível mostrar o extrato!\n");
        return;
    }
    filtrarOperacoesPorConta(vOp, tamOp, oper, &tamOper, idConta);
    if (tamOper == 0) {
        printf("Nenhuma operação foi realizada para esta conta. Extrato vazio!\n");
        return;
    }
    if (tamOper < 5) {
        nUltOper = tamOper;
    }
    for (int i = 0; i < tamOper - nUltOper; i += 1) {
        saldo += oper[i].valor;
    }
    printf("ID = %d\n", vContas[pos].id);
    printf("Cliente: %s\n", vContas[pos].cliente);
    saldoFormat = saldo;
    formatarValor(&saldoFormat, &sufixoSaldo);
    printf("Saldo anterior: %.2f%c\n", saldoFormat, sufixoSaldo);
    for (int i = tamOper - nUltOper; i < tamOper; i += 1) {
        saldo += oper[i].valor;
        valorFormat = oper[i].valor;
        formatarValor(&valorFormat, &sufixoValor);
        saldoFormat = saldo;
        formatarValor(&saldoFormat, &sufixoSaldo);
        printf("| %d | %s | %.2f%c | %.2f%c |\n", oper[i].id, nomeOperacao(oper[i].tipo), 
            valorFormat, sufixoValor, saldoFormat, sufixoSaldo);
    }
    printf("Saldo atual: %.2f%c", saldoFormat, sufixoSaldo);
    
}
