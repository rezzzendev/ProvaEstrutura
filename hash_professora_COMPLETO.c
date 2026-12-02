/*
 * Exercicio da professora - Tabela Hash (codigo original + main completo)
 * Compilar:  gcc hash_professora_COMPLETO.c -o hash && ./hash
 *
 * O que mudou em relacao ao codigo original:
 *   - main preenchido (itens a ate g)
 *   - 2 funcoes auxiliares novas: imprimeLivresOcupadas e consultaNotas
 *   - 2 bugs corrigidos (marcados com "CORRIGIDO"): liberaHash e sondagemQuadratica
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct aluno {
    int matricula;
    char nome[30];
    float N1, N2, N3, N4, MF;
};
struct hash {
    int qtd, TABLE_SIZE;
    struct aluno **itens;   /* vetor de PONTEIROS para aluno */
};
typedef struct hash Hash;

Hash* criaHash (int tamanho);
void liberaHash (Hash* ha);
int valorString (char *str);
int insereHash_SemColisao (Hash* ha, struct aluno al);
int buscaHash_Semcolisao (Hash* ha, int mat, struct aluno* al);
int insereHash_EnderAberto (Hash* ha, struct aluno al);
int buscaHash_EnderAberto (Hash* ha, int mat, struct aluno* al);
/* auxiliares novas */
void imprimeLivresOcupadas (Hash* ha);
void consultaNotas (Hash* ha, int mat);

int main()
{
    int i, pos;
    struct aluno al;

    //a) Criar uma tabela hash com 31 posições - use a função criaHash()
    Hash* ha = criaHash(31);
    if (ha == NULL) {
        printf("Erro ao criar a tabela hash!\n");
        return 1;
    }

    //b) Após a criação, imprima a quantidade de posições livres e ocupadas da tabela hash.
    imprimeLivresOcupadas(ha);

    //c) Inserir 25 alunos na tabela hash criada na alternativa a)
    //   Use as matriculas sequenciais começando com 2300, 2301,... até 2325 como chave.
    //   Use a função insereHash_SemColisao. Coloque valor zero nas notas e média.
    printf ("\n\nInserindo 25 alunos na tabela hash...");
    for (i = 0; i < 25; i++) {                 /* 25 alunos: 2300 ate 2324 */
        al.matricula = 2300 + i;
        sprintf(al.nome, "Aluno %d", al.matricula);
        al.N1 = al.N2 = al.N3 = al.N4 = al.MF = 0;
        if (insereHash_SemColisao(ha, al) == 0)
            printf("\nErro ao inserir a matricula %d", al.matricula);
    }

    //d) Após a inserção, imprima a quantidade de posições livres e ocupadas da tabela hash.
    imprimeLivresOcupadas(ha);

    //e) Atribua as notas para o aluno de matrícula 2305 e 2301 usando a tabela hash.
    //   OBS: Use a função buscaHash_Semcolisao (Dica: altere para retornar a posicão)
    //   Matricula 2305 - N1 = 6, N2 = 9, N3 = 5 e N4 = 8.
    //   Matricula 2301 - N1 = 9, N2 = 8, N3 = 9.5 e N4 = 10.
    printf ("\n\nAtribuindo as notas e calculando a média...");
    pos = buscaHash_Semcolisao(ha, 2305, &al);
    if (pos != -1) {
        /* altera DENTRO da tabela (ha->itens[pos]), nao na copia "al" */
        ha->itens[pos]->N1 = 6;
        ha->itens[pos]->N2 = 9;
        ha->itens[pos]->N3 = 5;
        ha->itens[pos]->N4 = 8;
        ha->itens[pos]->MF = (6 + 9 + 5 + 8) / 4.0;
    }
    pos = buscaHash_Semcolisao(ha, 2301, &al);
    if (pos != -1) {
        ha->itens[pos]->N1 = 9;
        ha->itens[pos]->N2 = 8;
        ha->itens[pos]->N3 = 9.5;
        ha->itens[pos]->N4 = 10;
        ha->itens[pos]->MF = (9 + 8 + 9.5 + 10) / 4.0;
    }

    // f) Busque as notas das matrícula 2301, 2302, 2305 e 2351.
    printf ("\n\nConsultando as notas...\n");
    consultaNotas(ha, 2301);
    consultaNotas(ha, 2302);
    consultaNotas(ha, 2305);
    consultaNotas(ha, 2351);

    // g) Desaloque a memória alocada para a tabela hash.
    liberaHash(ha);
    printf("\nMemoria liberada.\n");
    return 0;
}

/* Percorre a tabela e conta posicoes NULL (livres) e nao-NULL (ocupadas). */
void imprimeLivresOcupadas (Hash* ha)
{
    int i, livres = 0, ocupadas = 0;
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        if (ha->itens[i] == NULL)
            livres++;
        else
            ocupadas++;
    }
    printf("\nPosicoes livres: %d | ocupadas: %d", livres, ocupadas);
}

/* Busca a matricula na tabela e imprime as notas, ou avisa que nao achou. */
void consultaNotas (Hash* ha, int mat)
{
    struct aluno al;
    int pos = buscaHash_Semcolisao(ha, mat, &al);
    if (pos == -1)
        printf("Matricula %d: NAO encontrada\n", mat);
    else
        printf("Matricula %d (pos %2d): N1=%.1f N2=%.1f N3=%.1f N4=%.1f MF=%.2f\n",
               al.matricula, pos, al.N1, al.N2, al.N3, al.N4, al.MF);
}

/* Aloca a struct e o vetor de ponteiros; todas as posicoes comecam NULL. */
Hash* criaHash (int TABLE_SIZE)
{
    Hash* ha = (Hash*) malloc (sizeof (Hash));
    if (ha != NULL) {
        int i;
        ha->TABLE_SIZE = TABLE_SIZE;
        ha->itens = (struct aluno**) malloc (TABLE_SIZE * sizeof (struct aluno*));
        if (ha->itens == NULL)
        {
            free (ha);
            return NULL;
        }
        ha->qtd = 0;
        for (i = 0; i < ha->TABLE_SIZE; i++)
            ha->itens[i] = NULL;
    }
    return ha;
}

/* Libera cada aluno, depois o vetor, depois a struct. */
void liberaHash (Hash* ha)
{
    if (ha != NULL)
    {
        int i;
        for (i = 0; i < ha->TABLE_SIZE; i++)   /* CORRIGIDO: original era "for (i = 0; ha->qtd; i++)" */
        {
            if (ha->itens[i] != NULL)
                free (ha->itens[i]);
        }
        free (ha->itens);
        free (ha);
    }
}

/* Metodo da divisao: resto da divisao pelo tamanho da tabela. */
int chaveDivisao (int chave, int TABLE_SIZE)
{
    return (chave & 0x7FFFFFFF) % TABLE_SIZE;
}

/* Metodo da multiplicacao: parte fracionaria de chave*A, vezes o tamanho. */
int chaveMultiplicacao (int chave, int TABLE_SIZE)
{
    float A = 0.6180339887;
    float val = chave * A;
    val = val - (int) val;
    return (int) (TABLE_SIZE * val);
}

/* Metodo da dobra: XOR entre pedacos dos bits da chave. */
int chaveDobra (int chave, int TABLE_SIZE)
{
    int num_bits = 10;
    int parte1 = chave >> num_bits;
    int parte2 = chave & (TABLE_SIZE - 1);
    return (parte1 ^ parte2);
}

/* Converte uma string em inteiro (para usar o nome como chave). */
int valorString (char *str)
{
    int i, valor = 7;
    int tam = strlen(str);
    for (i = 0; i < tam; i++)
        valor = 31 * valor + (int) str[i];
    return valor;
}

/* Insere sem tratar colisao: se a posicao ja tiver alguem, SOBRESCREVE. Retorna 1/0. */
int insereHash_SemColisao (Hash* ha, struct aluno al)
{
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int chave = al.matricula;
    //int chave = valorString (al.nome);
    int pos = chaveDivisao (chave, ha->TABLE_SIZE);
    struct aluno* novo;
    novo = (struct aluno*) malloc (sizeof (struct aluno));
    if (novo == NULL)
        return 0;
    *novo = al;
    ha->itens[pos] = novo;
    ha->qtd++;
    return 1;
}

/* Busca mat; copia o aluno para *al; retorna a POSICAO ou -1 se nao achou. */
int buscaHash_Semcolisao (Hash* ha, int mat, struct aluno* al)
{
    if (ha == NULL)
        return -1;
    int pos = chaveDivisao (mat, ha->TABLE_SIZE);
    if (ha->itens[pos] == NULL || (ha->itens[pos])->matricula != mat)
        return -1;
    *al = *(ha->itens[pos]);
    return pos;
}

/* Tentativa i: pos, pos+1, pos+2, ... (volta ao inicio com %). */
int sondagemLinear (int pos, int i, int TABLE_SIZE)
{
    return ((pos + i) & 0x7FFFFFFF) % TABLE_SIZE;
}

/* Tentativa i: pos + 2i + 5i^2. */
int sondagemQuadratica (int pos, int i, int TABLE_SIZE)
{
    pos = pos + 2*i + 5*i*i;
    return ((pos & 0x7FFFFFFF) % TABLE_SIZE);   /* CORRIGIDO: faltavam os parenteses em (pos & 0x7FFFFFFF) */
}

/* Tentativa i: H1 + i*H2, com H2 calculado por uma 2a funcao (nunca 0). */
int duploHash (int H1, int chave, int i, int TABLE_SIZE)
{
    int H2 = chaveDivisao (chave, TABLE_SIZE-1) +1;
    return ((H1 + i*H2) & 0x7FFFFFFF) % TABLE_SIZE;
}

/* Insere tratando colisao: procura a proxima posicao livre. Retorna 1/0. */
int insereHash_EnderAberto (Hash* ha, struct aluno al)
{
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int chave = al.matricula;
    //int chave = valorString (al.nome);
    int i, pos, newPos;
    pos = chaveDivisao(chave, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++)
    {
        newPos = sondagemLinear (pos, i, ha->TABLE_SIZE);
        //newPos = sondagemQuadratica (pos, i, ha->TABLE_SIZE);
        //newPos = duploHash (pos, chave, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL)
        {
            struct aluno* novo;
            novo = (struct aluno*) malloc (sizeof(struct aluno));
            if (novo == NULL)
                return 0;
            *novo = al;
            ha->itens[newPos] = novo;
            ha->qtd++;
            return 1;
        }
    }
    return 0;
}

/* Busca com a MESMA sequencia da insercao. NULL no caminho = nao existe. Retorna 1/0. */
int buscaHash_EnderAberto (Hash* ha, int mat, struct aluno* al)
{
    if (ha == NULL)
        return 0;
    int i, pos, newPos;
    pos = chaveDivisao (mat, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++)
    {
        newPos = sondagemLinear (pos, i, ha->TABLE_SIZE);
        //newPos = sondagemQuadratica (pos, i, ha->TABLE_SIZE);
        //newPos = duploHash (pos, mat, i, ha->TABLE_SIZE);   /* original esquecia o i */
        if (ha->itens[newPos] == NULL)
            return 0;
        if (ha->itens[newPos]->matricula == mat)
        {
            *al = *(ha->itens[newPos]);
            return 1;
        }
    }
    return 0;
}
