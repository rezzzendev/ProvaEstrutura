/*
 * Questoes estilo prova - Tabela Hash (GABARITO, compilado e testado)
 * Compilar:  gcc hash_questoes_GABARITO.c -o q && ./q
 *
 * Base: as funcoes do template da professora (com os 2 bugs corrigidos).
 * Cada questao esta marcada com  ===== Qn =====
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* TEMPLATE DA PROFESSORA (resumido, mesmas funcoes)                   */
/* ------------------------------------------------------------------ */
struct aluno {
    int matricula;
    char nome[30];
    float N1, N2, N3, N4, MF;
};
typedef struct hash {
    int qtd, TABLE_SIZE;
    struct aluno **itens;
} Hash;

Hash* criaHash (int TABLE_SIZE)
{
    Hash* ha = (Hash*) malloc(sizeof(Hash));
    if (ha != NULL) {
        int i;
        ha->TABLE_SIZE = TABLE_SIZE;
        ha->itens = (struct aluno**) malloc(TABLE_SIZE * sizeof(struct aluno*));
        if (ha->itens == NULL) { free(ha); return NULL; }
        ha->qtd = 0;
        for (i = 0; i < ha->TABLE_SIZE; i++)
            ha->itens[i] = NULL;
    }
    return ha;
}

void liberaHash (Hash* ha)
{
    if (ha != NULL) {
        int i;
        for (i = 0; i < ha->TABLE_SIZE; i++)
            if (ha->itens[i] != NULL)
                free(ha->itens[i]);
        free(ha->itens);
        free(ha);
    }
}

int chaveDivisao (int chave, int TABLE_SIZE)
{
    return (chave & 0x7FFFFFFF) % TABLE_SIZE;
}

int chaveMultiplicacao (int chave, int TABLE_SIZE)
{
    float A = 0.6180339887;
    float val = chave * A;
    val = val - (int) val;
    return (int) (TABLE_SIZE * val);
}

int valorString (char *str)
{
    int i, valor = 7;
    int tam = strlen(str);
    for (i = 0; i < tam; i++)
        valor = 31 * valor + (int) str[i];
    return valor;
}

int sondagemLinear (int pos, int i, int TABLE_SIZE)
{
    return ((pos + i) & 0x7FFFFFFF) % TABLE_SIZE;
}

int sondagemQuadratica (int pos, int i, int TABLE_SIZE)
{
    pos = pos + 2*i + 5*i*i;
    return ((pos & 0x7FFFFFFF) % TABLE_SIZE);
}

int duploHash (int H1, int chave, int i, int TABLE_SIZE)
{
    int H2 = chaveDivisao(chave, TABLE_SIZE - 1) + 1;
    return ((H1 + i*H2) & 0x7FFFFFFF) % TABLE_SIZE;
}

int insereHash_EnderAberto (Hash* ha, struct aluno al)
{
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int i, pos, newPos;
    pos = chaveDivisao(al.matricula, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) {
            struct aluno* novo = (struct aluno*) malloc(sizeof(struct aluno));
            if (novo == NULL) return 0;
            *novo = al;
            ha->itens[newPos] = novo;
            ha->qtd++;
            return 1;
        }
    }
    return 0;
}

int buscaHash_EnderAberto (Hash* ha, int mat, struct aluno* al)
{
    if (ha == NULL) return 0;
    int i, pos, newPos;
    pos = chaveDivisao(mat, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) return 0;
        if (ha->itens[newPos]->matricula == mat) {
            *al = *(ha->itens[newPos]);
            return 1;
        }
    }
    return 0;
}

/* Monta um aluno com notas zeradas (so para deixar o main curto). */
struct aluno novoAluno (int mat, char *nome)
{
    struct aluno al;
    al.matricula = mat;
    strcpy(al.nome, nome);
    al.N1 = al.N2 = al.N3 = al.N4 = al.MF = 0;
    return al;
}

/* ===== Q1 ===== Completar o main do template -> ver hash_professora_COMPLETO.c */

/* ===== Q2 ===== Insercao com colisao: devolver a POSICAO e contar colisoes */

/* Igual a insereHash_EnderAberto, mas soma 1 em *colisoes quando o aluno
 * nao entra na primeira tentativa (i > 0). Retorna 1 se inseriu, 0 se nao. */
int insereHash_Conta (Hash* ha, struct aluno al, int *colisoes)
{
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int i, newPos;
    int pos = chaveDivisao(al.matricula, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) {
            struct aluno* novo = (struct aluno*) malloc(sizeof(struct aluno));
            if (novo == NULL) return 0;
            *novo = al;
            ha->itens[newPos] = novo;
            ha->qtd++;
            if (i > 0) (*colisoes)++;
            return 1;
        }
    }
    return 0;
}

/* Busca com enderecamento aberto que devolve a POSICAO (ou -1). */
int buscaPos_EnderAberto (Hash* ha, int mat)
{
    if (ha == NULL) return -1;
    int i, newPos;
    int pos = chaveDivisao(mat, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) return -1;
        if (ha->itens[newPos]->matricula == mat) return newPos;
    }
    return -1;
}

/* ===== Q3 ===== Simulacao a mao: linear x quadratica x duplo hash */

/* Insere as chaves numa tabela de inteiros (-1 = vazia) usando o metodo
 * escolhido (1 = linear, 2 = quadratica, 3 = duplo hash) e imprime a tabela. */
void simula (int *chaves, int n, int TAM, int metodo)
{
    int tab[50], i, k, newPos;
    for (i = 0; i < TAM; i++) tab[i] = -1;
    for (k = 0; k < n; k++) {
        int pos = chaveDivisao(chaves[k], TAM);
        for (i = 0; i < TAM; i++) {
            if (metodo == 1) newPos = sondagemLinear(pos, i, TAM);
            else if (metodo == 2) newPos = sondagemQuadratica(pos, i, TAM);
            else newPos = duploHash(pos, chaves[k], i, TAM);
            if (tab[newPos] == -1) { tab[newPos] = chaves[k]; break; }
        }
    }
    for (i = 0; i < TAM; i++) {
        if (tab[i] == -1) printf("[ - ]");
        else printf("[%3d]", tab[i]);
    }
    printf("\n");
}

/* ===== Q4 ===== Usar o NOME como chave */

/* Mesma insercao, mas a chave vem de valorString(al.nome). */
int insereHash_Nome (Hash* ha, struct aluno al)
{
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int i, newPos;
    int pos = chaveDivisao(valorString(al.nome), ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) {
            struct aluno* novo = (struct aluno*) malloc(sizeof(struct aluno));
            if (novo == NULL) return 0;
            *novo = al;
            ha->itens[newPos] = novo;
            ha->qtd++;
            return 1;
        }
    }
    return 0;
}

/* Busca pelo nome. String se compara com strcmp, NUNCA com ==. Retorna a posicao ou -1. */
int buscaHash_Nome (Hash* ha, char *nome, struct aluno* al)
{
    if (ha == NULL) return -1;
    int i, newPos;
    int pos = chaveDivisao(valorString(nome), ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) return -1;
        if (strcmp(ha->itens[newPos]->nome, nome) == 0) {
            *al = *(ha->itens[newPos]);
            return newPos;
        }
    }
    return -1;
}

/* ===== Q5 ===== Trocar o metodo da divisao pelo da multiplicacao */

/* Unica linha que muda em relacao a insereHash_EnderAberto: o calculo de pos. */
int insereHash_Mult (Hash* ha, struct aluno al)
{
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int i, newPos;
    int pos = chaveMultiplicacao(al.matricula, ha->TABLE_SIZE);   /* <- mudou aqui */
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) {
            struct aluno* novo = (struct aluno*) malloc(sizeof(struct aluno));
            if (novo == NULL) return 0;
            *novo = al;
            ha->itens[newPos] = novo;
            ha->qtd++;
            return newPos;     /* devolve a posicao so para conferir no main */
        }
    }
    return -1;
}

/* ===== Q6 ===== Atribuir notas pela tabela (com enderecamento aberto) */

/* Acha o aluno e altera as notas DENTRO da tabela. Retorna 1 se achou, 0 se nao. */
int atribuiNotas (Hash* ha, int mat, float n1, float n2, float n3, float n4)
{
    int pos = buscaPos_EnderAberto(ha, mat);
    if (pos == -1) return 0;
    ha->itens[pos]->N1 = n1;
    ha->itens[pos]->N2 = n2;
    ha->itens[pos]->N3 = n3;
    ha->itens[pos]->N4 = n4;
    ha->itens[pos]->MF = (n1 + n2 + n3 + n4) / 4.0;
    return 1;
}

/* ===== Q7 ===== Imprimir a tabela + relatorio */

/* Imprime cada posicao e, no fim: ocupadas, fator de carga, media da turma
 * e quantos estao aprovados (MF >= 6). */
void relatorio (Hash* ha)
{
    int i, aprovados = 0;
    float soma = 0;
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        if (ha->itens[i] == NULL) {
            printf("  %2d: (vazia)\n", i);
        } else {
            struct aluno *a = ha->itens[i];
            printf("  %2d: %d  %-12s MF=%.2f\n", i, a->matricula, a->nome, a->MF);
            soma += a->MF;
            if (a->MF >= 6) aprovados++;
        }
    }
    printf("  Ocupadas: %d de %d | fator de carga: %.2f\n",
           ha->qtd, ha->TABLE_SIZE, (float) ha->qtd / ha->TABLE_SIZE);
    if (ha->qtd > 0)
        printf("  Media da turma: %.2f | aprovados: %d\n", soma / ha->qtd, aprovados);
}

/* ===== Q8 ===== Hash -> vetor ordenado (estilo APA01) */

/* Copia os alunos (so as posicoes nao-NULL) para v. Retorna quantos copiou. */
int hashParaVetor (Hash* ha, struct aluno *v)
{
    int i, n = 0;
    for (i = 0; i < ha->TABLE_SIZE; i++)
        if (ha->itens[i] != NULL)
            v[n++] = *(ha->itens[i]);
    return n;
}

/* Bubble sort por MF decrescente; empate -> matricula crescente. */
void ordenaPorMedia (struct aluno *v, int n)
{
    int i, j;
    struct aluno aux;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (v[j].MF < v[j+1].MF ||
               (v[j].MF == v[j+1].MF && v[j].matricula > v[j+1].matricula)) {
                aux = v[j]; v[j] = v[j+1]; v[j+1] = aux;
            }
}

/* ===== Q9 ===== Remover (sem colisao e com enderecamento aberto) */

/* Sem colisao: so libera e coloca NULL. Retorna 1 se removeu. */
int removeHash_SemColisao (Hash* ha, int mat)
{
    if (ha == NULL) return 0;
    int pos = chaveDivisao(mat, ha->TABLE_SIZE);
    if (ha->itens[pos] == NULL || ha->itens[pos]->matricula != mat)
        return 0;
    free(ha->itens[pos]);
    ha->itens[pos] = NULL;
    ha->qtd--;
    return 1;
}

/* Com enderecamento aberto: depois de abrir o "buraco", os alunos que vem
 * logo depois (ate o proximo NULL) sao tirados e reinseridos, senao a busca
 * para no buraco e "perde" quem colidiu. Retorna 1 se removeu. */
int removeHash_EnderAberto (Hash* ha, int mat)
{
    int pos = buscaPos_EnderAberto(ha, mat);
    if (pos == -1) return 0;
    free(ha->itens[pos]);
    ha->itens[pos] = NULL;
    ha->qtd--;

    int i = (pos + 1) % ha->TABLE_SIZE;
    while (ha->itens[i] != NULL) {
        struct aluno tmp = *(ha->itens[i]);   /* guarda uma copia */
        free(ha->itens[i]);
        ha->itens[i] = NULL;
        ha->qtd--;
        insereHash_EnderAberto(ha, tmp);      /* reinsere no lugar certo */
        i = (i + 1) % ha->TABLE_SIZE;
    }
    return 1;
}

/* ===== Q10 ===== Frequencia de palavras (estilo 1VA) */

struct palavra {
    char texto[30];
    int freq;
};
typedef struct {
    int qtd, TABLE_SIZE;
    struct palavra **itens;
} HashP;

/* Cria a tabela de palavras com todas as posicoes NULL. */
HashP* criaHashP (int TAM)
{
    HashP* hp = (HashP*) malloc(sizeof(HashP));
    if (hp == NULL) return NULL;
    hp->itens = (struct palavra**) malloc(TAM * sizeof(struct palavra*));
    if (hp->itens == NULL) { free(hp); return NULL; }
    hp->TABLE_SIZE = TAM;
    hp->qtd = 0;
    for (int i = 0; i < TAM; i++) hp->itens[i] = NULL;
    return hp;
}

/* Libera as palavras, o vetor e a struct. */
void liberaHashP (HashP* hp)
{
    if (hp == NULL) return;
    for (int i = 0; i < hp->TABLE_SIZE; i++)
        if (hp->itens[i] != NULL) free(hp->itens[i]);
    free(hp->itens);
    free(hp);
}

/* Busca e insercao num laco so: achou -> freq++; achou NULL -> insere com freq 1. */
int contaPalavra (HashP* hp, char *w)
{
    int pos = chaveDivisao(valorString(w), hp->TABLE_SIZE);
    for (int i = 0; i < hp->TABLE_SIZE; i++) {
        int np = sondagemLinear(pos, i, hp->TABLE_SIZE);
        if (hp->itens[np] == NULL) {                       /* nao existe: insere */
            struct palavra* novo = (struct palavra*) malloc(sizeof(struct palavra));
            if (novo == NULL) return 0;
            strcpy(novo->texto, w);
            novo->freq = 1;
            hp->itens[np] = novo;
            hp->qtd++;
            return 1;
        }
        if (strcmp(hp->itens[np]->texto, w) == 0) {        /* ja existe: conta */
            hp->itens[np]->freq++;
            return 1;
        }
    }
    return 0;                                              /* tabela cheia */
}

/* Retorna a frequencia da palavra (0 se nao aparece). */
int buscaFreq (HashP* hp, char *w)
{
    int pos = chaveDivisao(valorString(w), hp->TABLE_SIZE);
    for (int i = 0; i < hp->TABLE_SIZE; i++) {
        int np = sondagemLinear(pos, i, hp->TABLE_SIZE);
        if (hp->itens[np] == NULL) return 0;
        if (strcmp(hp->itens[np]->texto, w) == 0) return hp->itens[np]->freq;
    }
    return 0;
}

/* ===== Q11 ===== Encadeamento separado (lista em cada posicao) */

struct no {
    struct aluno dado;
    struct no *prox;
};
typedef struct {
    int qtd, TABLE_SIZE;
    struct no **itens;      /* cada posicao = inicio de uma lista */
} HashL;

/* Cria a tabela; toda lista comeca vazia (NULL). */
HashL* criaHashL (int TAM)
{
    HashL* hl = (HashL*) malloc(sizeof(HashL));
    if (hl == NULL) return NULL;
    hl->itens = (struct no**) malloc(TAM * sizeof(struct no*));
    if (hl->itens == NULL) { free(hl); return NULL; }
    hl->TABLE_SIZE = TAM;
    hl->qtd = 0;
    for (int i = 0; i < TAM; i++) hl->itens[i] = NULL;
    return hl;
}

/* Insere no INICIO da lista da posicao. Nunca "enche". Retorna 1/0. */
int insereHashL (HashL* hl, struct aluno al)
{
    int pos = chaveDivisao(al.matricula, hl->TABLE_SIZE);
    struct no *novo = (struct no*) malloc(sizeof(struct no));
    if (novo == NULL) return 0;
    novo->dado = al;
    novo->prox = hl->itens[pos];
    hl->itens[pos] = novo;
    hl->qtd++;
    return 1;
}

/* Percorre so a lista da posicao calculada. Retorna 1 se achou. */
int buscaHashL (HashL* hl, int mat, struct aluno *al)
{
    int pos = chaveDivisao(mat, hl->TABLE_SIZE);
    struct no *p = hl->itens[pos];
    while (p != NULL) {
        if (p->dado.matricula == mat) { *al = p->dado; return 1; }
        p = p->prox;
    }
    return 0;
}

/* Libera cada lista no por no, depois o vetor e a struct. */
void liberaHashL (HashL* hl)
{
    if (hl == NULL) return;
    for (int i = 0; i < hl->TABLE_SIZE; i++) {
        struct no *p = hl->itens[i];
        while (p != NULL) {
            struct no *aux = p;
            p = p->prox;
            free(aux);
        }
    }
    free(hl->itens);
    free(hl);
}

/* ------------------------------------------------------------------ */
int main()
{
    int i, colisoes = 0;
    struct aluno al;

    /* ---------- Q2 ---------- */
    printf("===== Q2 =====\n");
    Hash* ha = criaHash(31);
    for (i = 0; i < 25; i++) {
        char nome[30];
        sprintf(nome, "Aluno %d", 2300 + i);
        insereHash_Conta(ha, novoAluno(2300 + i, nome), &colisoes);
    }
    insereHash_Conta(ha, novoAluno(2331, "Bia"), &colisoes);
    insereHash_Conta(ha, novoAluno(2332, "Caio"), &colisoes);
    insereHash_Conta(ha, novoAluno(2362, "Duda"), &colisoes);
    printf("Colisoes: %d\n", colisoes);
    int mats[] = {2300, 2324, 2331, 2332, 2362, 2400};
    for (i = 0; i < 6; i++)
        printf("  %d -> hash %2d, posicao %2d\n", mats[i],
               chaveDivisao(mats[i], 31), buscaPos_EnderAberto(ha, mats[i]));

    /* ---------- Q6 ---------- */
    printf("\n===== Q6 =====\n");
    atribuiNotas(ha, 2301, 9, 8, 9.5, 10);
    atribuiNotas(ha, 2305, 6, 9, 5, 8);
    atribuiNotas(ha, 2331, 7, 8, 6, 9);
    atribuiNotas(ha, 2362, 3, 4, 5, 2);
    if (atribuiNotas(ha, 2400, 10, 10, 10, 10) == 0)
        printf("  2400 nao existe, notas nao atribuidas\n");
    if (buscaHash_EnderAberto(ha, 2331, &al))
        printf("  2331 %s: N1=%.1f N2=%.1f N3=%.1f N4=%.1f MF=%.2f\n",
               al.nome, al.N1, al.N2, al.N3, al.N4, al.MF);

    /* ---------- Q7 ---------- */
    printf("\n===== Q7 =====\n");
    relatorio(ha);

    /* ---------- Q8 ---------- */
    printf("\n===== Q8 =====\n");
    struct aluno *v = (struct aluno*) malloc(ha->qtd * sizeof(struct aluno));
    int n = hashParaVetor(ha, v);
    ordenaPorMedia(v, n);
    printf("Top 5 por media:\n");
    for (i = 0; i < 5 && i < n; i++)
        printf("  %do: %d %-10s MF=%.2f\n", i + 1, v[i].matricula, v[i].nome, v[i].MF);
    free(v);

    /* ---------- Q9 ---------- */
    printf("\n===== Q9 =====\n");
    printf("Remove 2331: %d\n", removeHash_EnderAberto(ha, 2331));
    printf("  2331 -> posicao %d\n", buscaPos_EnderAberto(ha, 2331));
    printf("  2332 -> posicao %d\n", buscaPos_EnderAberto(ha, 2332));
    printf("  2362 -> posicao %d\n", buscaPos_EnderAberto(ha, 2362));
    printf("  ocupadas: %d\n", ha->qtd);
    liberaHash(ha);

    Hash* hs = criaHash(31);           /* versao sem colisao */
    struct aluno a1 = novoAluno(2305, "Ana");
    int p = chaveDivisao(a1.matricula, 31);
    hs->itens[p] = (struct aluno*) malloc(sizeof(struct aluno));
    *(hs->itens[p]) = a1;
    hs->qtd++;
    int r1 = removeHash_SemColisao(hs, 2305);   /* 1: removeu */
    int r2 = removeHash_SemColisao(hs, 2305);   /* 0: ja nao existe */
    printf("Sem colisao: remove 2305 = %d, remove de novo = %d, qtd = %d\n", r1, r2, hs->qtd);
    liberaHash(hs);

    /* ---------- Q3 ---------- */
    printf("\n===== Q3 =====\n");
    int chaves[] = {10, 17, 24, 5};
    printf("Linear:     "); simula(chaves, 4, 7, 1);
    printf("Quadratica: "); simula(chaves, 4, 7, 2);
    printf("Duplo hash: "); simula(chaves, 4, 7, 3);

    /* ---------- Q4 ---------- */
    printf("\n===== Q4 =====\n");
    Hash* hn = criaHash(31);
    char *nomes[] = {"Ana", "Bruno", "Carla", "Diego"};
    for (i = 0; i < 4; i++)
        insereHash_Nome(hn, novoAluno(2300 + i, nomes[i]));
    int pn = buscaHash_Nome(hn, "Carla", &al);
    printf("  Carla -> posicao %d, matricula %d\n", pn, al.matricula);
    printf("  Zeca  -> posicao %d\n", buscaHash_Nome(hn, "Zeca", &al));
    liberaHash(hn);

    /* ---------- Q5 ---------- */
    printf("\n===== Q5 =====\n");
    Hash* hm = criaHash(31);
    for (i = 0; i < 5; i++)
        printf("  %d -> divisao %2d | multiplicacao %2d (ficou em %2d)\n", 2300 + i,
               chaveDivisao(2300 + i, 31), chaveMultiplicacao(2300 + i, 31),
               insereHash_Mult(hm, novoAluno(2300 + i, "x")));
    liberaHash(hm);

    /* ---------- Q10 ---------- */
    printf("\n===== Q10 =====\n");
    HashP* hp = criaHashP(31);
    char texto[] = "o gato e o rato e o cao";
    char *w = strtok(texto, " ");
    while (w != NULL) {
        contaPalavra(hp, w);
        w = strtok(NULL, " ");
    }
    printf("  Distintas: %d\n", hp->qtd);
    printf("  o=%d e=%d gato=%d peixe=%d\n", buscaFreq(hp, "o"), buscaFreq(hp, "e"),
           buscaFreq(hp, "gato"), buscaFreq(hp, "peixe"));
    liberaHashP(hp);

    /* ---------- Q11 ---------- */
    printf("\n===== Q11 =====\n");
    HashL* hl = criaHashL(31);
    insereHashL(hl, novoAluno(2300, "Ana"));
    insereHashL(hl, novoAluno(2331, "Bia"));    /* mesma posicao 6 */
    insereHashL(hl, novoAluno(2362, "Duda"));   /* mesma posicao 6 */
    printf("  Lista da posicao 6: ");
    for (struct no *q = hl->itens[6]; q != NULL; q = q->prox)
        printf("%d -> ", q->dado.matricula);
    printf("NULL\n");
    printf("  busca 2331: %d | busca 2393: %d\n",
           buscaHashL(hl, 2331, &al), buscaHashL(hl, 2393, &al));
    liberaHashL(hl);

    return 0;
}

















































/*
 * Questoes estilo prova - Tabela Hash (GABARITO, compilado e testado)
 * Compilar:  gcc hash_questoes_GABARITO.c -o q && ./q
 *
 * Base: as funcoes do template da professora (com os 2 bugs corrigidos).
 * Cada questao esta marcada com  ===== Qn =====
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* TEMPLATE DA PROFESSORA (resumido, mesmas funcoes)                   */
/* ------------------------------------------------------------------ */
struct aluno {
    int matricula;
    char nome[30];
    float N1, N2, N3, N4, MF;
};
typedef struct hash {
    int qtd, TABLE_SIZE;
    struct aluno **itens;
} Hash;

Hash* criaHash (int TABLE_SIZE)
{
    Hash* ha = (Hash*) malloc(sizeof(Hash));
    if (ha != NULL) {
        int i;
        ha->TABLE_SIZE = TABLE_SIZE;
        ha->itens = (struct aluno**) malloc(TABLE_SIZE * sizeof(struct aluno*));
        if (ha->itens == NULL) { free(ha); return NULL; }
        ha->qtd = 0;
        for (i = 0; i < ha->TABLE_SIZE; i++)
            ha->itens[i] = NULL;
    }
    return ha;
}

void liberaHash (Hash* ha)
{
    if (ha != NULL) {
        int i;
        for (i = 0; i < ha->TABLE_SIZE; i++)
            if (ha->itens[i] != NULL)
                free(ha->itens[i]);
        free(ha->itens);
        free(ha);
    }
}

int chaveDivisao (int chave, int TABLE_SIZE)
{
    return (chave & 0x7FFFFFFF) % TABLE_SIZE;
}

int chaveMultiplicacao (int chave, int TABLE_SIZE)
{
    float A = 0.6180339887;
    float val = chave * A;
    val = val - (int) val;
    return (int) (TABLE_SIZE * val);
}

int valorString (char *str)
{
    int i, valor = 7;
    int tam = strlen(str);
    for (i = 0; i < tam; i++)
        valor = 31 * valor + (int) str[i];
    return valor;
}

int sondagemLinear (int pos, int i, int TABLE_SIZE)
{
    return ((pos + i) & 0x7FFFFFFF) % TABLE_SIZE;
}

int sondagemQuadratica (int pos, int i, int TABLE_SIZE)
{
    pos = pos + 2*i + 5*i*i;
    return ((pos & 0x7FFFFFFF) % TABLE_SIZE);
}

int duploHash (int H1, int chave, int i, int TABLE_SIZE)
{
    int H2 = chaveDivisao(chave, TABLE_SIZE - 1) + 1;
    return ((H1 + i*H2) & 0x7FFFFFFF) % TABLE_SIZE;
}

int insereHash_EnderAberto (Hash* ha, struct aluno al)
{
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int i, pos, newPos;
    pos = chaveDivisao(al.matricula, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) {
            struct aluno* novo = (struct aluno*) malloc(sizeof(struct aluno));
            if (novo == NULL) return 0;
            *novo = al;
            ha->itens[newPos] = novo;
            ha->qtd++;
            return 1;
        }
    }
    return 0;
}

int buscaHash_EnderAberto (Hash* ha, int mat, struct aluno* al)
{
    if (ha == NULL) return 0;
    int i, pos, newPos;
    pos = chaveDivisao(mat, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) return 0;
        if (ha->itens[newPos]->matricula == mat) {
            *al = *(ha->itens[newPos]);
            return 1;
        }
    }
    return 0;
}

/* Monta um aluno com notas zeradas (so para deixar o main curto). */
struct aluno novoAluno (int mat, char *nome)
{
    struct aluno al;
    al.matricula = mat;
    strcpy(al.nome, nome);
    al.N1 = al.N2 = al.N3 = al.N4 = al.MF = 0;
    return al;
}

/* ===== Q1 ===== Completar o main do template -> ver hash_professora_COMPLETO.c */

/* ===== Q2 ===== Insercao com colisao: devolver a POSICAO e contar colisoes */

/* Igual a insereHash_EnderAberto, mas soma 1 em *colisoes quando o aluno
 * nao entra na primeira tentativa (i > 0). Retorna 1 se inseriu, 0 se nao. */
int insereHash_Conta (Hash* ha, struct aluno al, int *colisoes)
{
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int i, newPos;
    int pos = chaveDivisao(al.matricula, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) {
            struct aluno* novo = (struct aluno*) malloc(sizeof(struct aluno));
            if (novo == NULL) return 0;
            *novo = al;
            ha->itens[newPos] = novo;
            ha->qtd++;
            if (i > 0) (*colisoes)++;
            return 1;
        }
    }
    return 0;
}

/* Busca com enderecamento aberto que devolve a POSICAO (ou -1). */
int buscaPos_EnderAberto (Hash* ha, int mat)
{
    if (ha == NULL) return -1;
    int i, newPos;
    int pos = chaveDivisao(mat, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) return -1;
        if (ha->itens[newPos]->matricula == mat) return newPos;
    }
    return -1;
}

/* ===== Q3 ===== Simulacao a mao: linear x quadratica x duplo hash */

/* Insere as chaves numa tabela de inteiros (-1 = vazia) usando o metodo
 * escolhido (1 = linear, 2 = quadratica, 3 = duplo hash) e imprime a tabela. */
void simula (int *chaves, int n, int TAM, int metodo)
{
    int tab[50], i, k, newPos;
    for (i = 0; i < TAM; i++) tab[i] = -1;
    for (k = 0; k < n; k++) {
        int pos = chaveDivisao(chaves[k], TAM);
        for (i = 0; i < TAM; i++) {
            if (metodo == 1) newPos = sondagemLinear(pos, i, TAM);
            else if (metodo == 2) newPos = sondagemQuadratica(pos, i, TAM);
            else newPos = duploHash(pos, chaves[k], i, TAM);
            if (tab[newPos] == -1) { tab[newPos] = chaves[k]; break; }
        }
    }
    for (i = 0; i < TAM; i++) {
        if (tab[i] == -1) printf("[ - ]");
        else printf("[%3d]", tab[i]);
    }
    printf("\n");
}

/* ===== Q4 ===== Usar o NOME como chave */

/* Mesma insercao, mas a chave vem de valorString(al.nome). */
int insereHash_Nome (Hash* ha, struct aluno al)
{
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int i, newPos;
    int pos = chaveDivisao(valorString(al.nome), ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) {
            struct aluno* novo = (struct aluno*) malloc(sizeof(struct aluno));
            if (novo == NULL) return 0;
            *novo = al;
            ha->itens[newPos] = novo;
            ha->qtd++;
            return 1;
        }
    }
    return 0;
}

/* Busca pelo nome. String se compara com strcmp, NUNCA com ==. Retorna a posicao ou -1. */
int buscaHash_Nome (Hash* ha, char *nome, struct aluno* al)
{
    if (ha == NULL) return -1;
    int i, newPos;
    int pos = chaveDivisao(valorString(nome), ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) return -1;
        if (strcmp(ha->itens[newPos]->nome, nome) == 0) {
            *al = *(ha->itens[newPos]);
            return newPos;
        }
    }
    return -1;
}

/* ===== Q5 ===== Trocar o metodo da divisao pelo da multiplicacao */

/* Unica linha que muda em relacao a insereHash_EnderAberto: o calculo de pos. */
int insereHash_Mult (Hash* ha, struct aluno al)
{
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int i, newPos;
    int pos = chaveMultiplicacao(al.matricula, ha->TABLE_SIZE);   /* <- mudou aqui */
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) {
            struct aluno* novo = (struct aluno*) malloc(sizeof(struct aluno));
            if (novo == NULL) return 0;
            *novo = al;
            ha->itens[newPos] = novo;
            ha->qtd++;
            return newPos;     /* devolve a posicao so para conferir no main */
        }
    }
    return -1;
}

/* ===== Q6 ===== Atribuir notas pela tabela (com enderecamento aberto) */

/* Acha o aluno e altera as notas DENTRO da tabela. Retorna 1 se achou, 0 se nao. */
int atribuiNotas (Hash* ha, int mat, float n1, float n2, float n3, float n4)
{
    int pos = buscaPos_EnderAberto(ha, mat);
    if (pos == -1) return 0;
    ha->itens[pos]->N1 = n1;
    ha->itens[pos]->N2 = n2;
    ha->itens[pos]->N3 = n3;
    ha->itens[pos]->N4 = n4;
    ha->itens[pos]->MF = (n1 + n2 + n3 + n4) / 4.0;
    return 1;
}

/* ===== Q7 ===== Imprimir a tabela + relatorio */

/* Imprime cada posicao e, no fim: ocupadas, fator de carga, media da turma
 * e quantos estao aprovados (MF >= 6). */
void relatorio (Hash* ha)
{
    int i, aprovados = 0;
    float soma = 0;
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        if (ha->itens[i] == NULL) {
            printf("  %2d: (vazia)\n", i);
        } else {
            struct aluno *a = ha->itens[i];
            printf("  %2d: %d  %-12s MF=%.2f\n", i, a->matricula, a->nome, a->MF);
            soma += a->MF;
            if (a->MF >= 6) aprovados++;
        }
    }
    printf("  Ocupadas: %d de %d | fator de carga: %.2f\n",
           ha->qtd, ha->TABLE_SIZE, (float) ha->qtd / ha->TABLE_SIZE);
    if (ha->qtd > 0)
        printf("  Media da turma: %.2f | aprovados: %d\n", soma / ha->qtd, aprovados);
}

/* ===== Q8 ===== Hash -> vetor ordenado (estilo APA01) */

/* Copia os alunos (so as posicoes nao-NULL) para v. Retorna quantos copiou. */
int hashParaVetor (Hash* ha, struct aluno *v)
{
    int i, n = 0;
    for (i = 0; i < ha->TABLE_SIZE; i++)
        if (ha->itens[i] != NULL)
            v[n++] = *(ha->itens[i]);
    return n;
}

/* Bubble sort por MF decrescente; empate -> matricula crescente. */
void ordenaPorMedia (struct aluno *v, int n)
{
    int i, j;
    struct aluno aux;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (v[j].MF < v[j+1].MF ||
               (v[j].MF == v[j+1].MF && v[j].matricula > v[j+1].matricula)) {
                aux = v[j]; v[j] = v[j+1]; v[j+1] = aux;
            }
}

/* ===== Q9 ===== Remover (sem colisao e com enderecamento aberto) */

/* Sem colisao: so libera e coloca NULL. Retorna 1 se removeu. */
int removeHash_SemColisao (Hash* ha, int mat)
{
    if (ha == NULL) return 0;
    int pos = chaveDivisao(mat, ha->TABLE_SIZE);
    if (ha->itens[pos] == NULL || ha->itens[pos]->matricula != mat)
        return 0;
    free(ha->itens[pos]);
    ha->itens[pos] = NULL;
    ha->qtd--;
    return 1;
}

/* Com enderecamento aberto: depois de abrir o "buraco", os alunos que vem
 * logo depois (ate o proximo NULL) sao tirados e reinseridos, senao a busca
 * para no buraco e "perde" quem colidiu. Retorna 1 se removeu. */
int removeHash_EnderAberto (Hash* ha, int mat)
{
    int pos = buscaPos_EnderAberto(ha, mat);
    if (pos == -1) return 0;
    free(ha->itens[pos]);
    ha->itens[pos] = NULL;
    ha->qtd--;

    int i = (pos + 1) % ha->TABLE_SIZE;
    while (ha->itens[i] != NULL) {
        struct aluno tmp = *(ha->itens[i]);   /* guarda uma copia */
        free(ha->itens[i]);
        ha->itens[i] = NULL;
        ha->qtd--;
        insereHash_EnderAberto(ha, tmp);      /* reinsere no lugar certo */
        i = (i + 1) % ha->TABLE_SIZE;
    }
    return 1;
}

/* ===== Q10 ===== Frequencia de palavras (estilo 1VA) */

struct palavra {
    char texto[30];
    int freq;
};
typedef struct {
    int qtd, TABLE_SIZE;
    struct palavra **itens;
} HashP;

/* Cria a tabela de palavras com todas as posicoes NULL. */
HashP* criaHashP (int TAM)
{
    HashP* hp = (HashP*) malloc(sizeof(HashP));
    if (hp == NULL) return NULL;
    hp->itens = (struct palavra**) malloc(TAM * sizeof(struct palavra*));
    if (hp->itens == NULL) { free(hp); return NULL; }
    hp->TABLE_SIZE = TAM;
    hp->qtd = 0;
    for (int i = 0; i < TAM; i++) hp->itens[i] = NULL;
    return hp;
}

/* Libera as palavras, o vetor e a struct. */
void liberaHashP (HashP* hp)
{
    if (hp == NULL) return;
    for (int i = 0; i < hp->TABLE_SIZE; i++)
        if (hp->itens[i] != NULL) free(hp->itens[i]);
    free(hp->itens);
    free(hp);
}

/* Busca e insercao num laco so: achou -> freq++; achou NULL -> insere com freq 1. */
int contaPalavra (HashP* hp, char *w)
{
    int pos = chaveDivisao(valorString(w), hp->TABLE_SIZE);
    for (int i = 0; i < hp->TABLE_SIZE; i++) {
        int np = sondagemLinear(pos, i, hp->TABLE_SIZE);
        if (hp->itens[np] == NULL) {                       /* nao existe: insere */
            struct palavra* novo = (struct palavra*) malloc(sizeof(struct palavra));
            if (novo == NULL) return 0;
            strcpy(novo->texto, w);
            novo->freq = 1;
            hp->itens[np] = novo;
            hp->qtd++;
            return 1;
        }
        if (strcmp(hp->itens[np]->texto, w) == 0) {        /* ja existe: conta */
            hp->itens[np]->freq++;
            return 1;
        }
    }
    return 0;                                              /* tabela cheia */
}

/* Retorna a frequencia da palavra (0 se nao aparece). */
int buscaFreq (HashP* hp, char *w)
{
    int pos = chaveDivisao(valorString(w), hp->TABLE_SIZE);
    for (int i = 0; i < hp->TABLE_SIZE; i++) {
        int np = sondagemLinear(pos, i, hp->TABLE_SIZE);
        if (hp->itens[np] == NULL) return 0;
        if (strcmp(hp->itens[np]->texto, w) == 0) return hp->itens[np]->freq;
    }
    return 0;
}

/* ===== Q11 ===== Encadeamento separado (lista em cada posicao) */

struct no {
    struct aluno dado;
    struct no *prox;
};
typedef struct {
    int qtd, TABLE_SIZE;
    struct no **itens;      /* cada posicao = inicio de uma lista */
} HashL;

/* Cria a tabela; toda lista comeca vazia (NULL). */
HashL* criaHashL (int TAM)
{
    HashL* hl = (HashL*) malloc(sizeof(HashL));
    if (hl == NULL) return NULL;
    hl->itens = (struct no**) malloc(TAM * sizeof(struct no*));
    if (hl->itens == NULL) { free(hl); return NULL; }
    hl->TABLE_SIZE = TAM;
    hl->qtd = 0;
    for (int i = 0; i < TAM; i++) hl->itens[i] = NULL;
    return hl;
}

/* Insere no INICIO da lista da posicao. Nunca "enche". Retorna 1/0. */
int insereHashL (HashL* hl, struct aluno al)
{
    int pos = chaveDivisao(al.matricula, hl->TABLE_SIZE);
    struct no *novo = (struct no*) malloc(sizeof(struct no));
    if (novo == NULL) return 0;
    novo->dado = al;
    novo->prox = hl->itens[pos];
    hl->itens[pos] = novo;
    hl->qtd++;
    return 1;
}

/* Percorre so a lista da posicao calculada. Retorna 1 se achou. */
int buscaHashL (HashL* hl, int mat, struct aluno *al)
{
    int pos = chaveDivisao(mat, hl->TABLE_SIZE);
    struct no *p = hl->itens[pos];
    while (p != NULL) {
        if (p->dado.matricula == mat) { *al = p->dado; return 1; }
        p = p->prox;
    }
    return 0;
}

/* Libera cada lista no por no, depois o vetor e a struct. */
void liberaHashL (HashL* hl)
{
    if (hl == NULL) return;
    for (int i = 0; i < hl->TABLE_SIZE; i++) {
        struct no *p = hl->itens[i];
        while (p != NULL) {
            struct no *aux = p;
            p = p->prox;
            free(aux);
        }
    }
    free(hl->itens);
    free(hl);
}

/* ===== Q12 ===== Passar tudo para um vetor, ordenar e inserir de novo na MESMA tabela */

/* Reorganiza a tabela: hash -> vetor -> ordena por media (decrescente) ->
 * esvazia a tabela -> reinsere na ordem do vetor.
 * Por que muda algo? Com sondagem linear, quem entra PRIMEIRO fica na posicao
 * "certa"; quem colide vai para a frente. Ordenar muda quem entra primeiro,
 * entao muda quem ocupa cada posicao.
 * Retorna quantos alunos foram reinseridos (0 se tabela vazia ou erro). */
int reorganizaHash (Hash* ha)
{
    if (ha == NULL || ha->qtd == 0) return 0;
    int i, n;

    struct aluno *v = (struct aluno*) malloc(ha->qtd * sizeof(struct aluno));
    if (v == NULL) return 0;

    n = hashParaVetor(ha, v);          /* 1) copia tudo para o vetor        */
    ordenaPorMedia(v, n);              /* 2) ordena                         */

    for (i = 0; i < ha->TABLE_SIZE; i++) {   /* 3) esvazia a tabela         */
        if (ha->itens[i] != NULL) {
            free(ha->itens[i]);        /* libera o aluno (ja foi copiado)   */
            ha->itens[i] = NULL;       /* e marca a posicao como vazia      */
        }
    }
    ha->qtd = 0;                       /* senao o insere acha que esta cheia */

    for (i = 0; i < n; i++)            /* 4) reinsere na ordem do vetor     */
        insereHash_EnderAberto(ha, v[i]);

    free(v);
    return n;
}

/* ===== Q13 ===== Idem, mas numa tabela MAIOR (rehash), ordenando por matricula */

/* Bubble sort por matricula crescente. */
void ordenaPorMatricula (struct aluno *v, int n)
{
    int i, j;
    struct aluno aux;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (v[j].matricula > v[j+1].matricula) {
                aux = v[j]; v[j] = v[j+1]; v[j+1] = aux;
            }
}

/* Cria uma tabela nova com novoTam posicoes, passa todos os alunos da antiga
 * (via vetor ordenado por matricula), libera a antiga e devolve a nova.
 * Retorna NULL (e NAO mexe na antiga) se novoTam < qtd ou faltar memoria.
 * Uso:  Hash* t = redimensionaHash(ha, 61);  if (t != NULL) ha = t;          */
Hash* redimensionaHash (Hash* ha, int novoTam)
{
    if (ha == NULL || novoTam < ha->qtd) return NULL;
    int i, n;

    struct aluno *v = (struct aluno*) malloc((ha->qtd > 0 ? ha->qtd : 1) * sizeof(struct aluno));
    if (v == NULL) return NULL;

    Hash* nova = criaHash(novoTam);
    if (nova == NULL) { free(v); return NULL; }

    n = hashParaVetor(ha, v);
    ordenaPorMatricula(v, n);
    for (i = 0; i < n; i++)
        insereHash_EnderAberto(nova, v[i]);   /* usa novoTam: posicoes recalculadas */

    free(v);
    liberaHash(ha);                           /* a antiga nao serve mais */
    return nova;
}

/* ------------------------------------------------------------------ */
int main()
{
    int i, colisoes = 0;
    struct aluno al;

    /* ---------- Q2 ---------- */
    printf("===== Q2 =====\n");
    Hash* ha = criaHash(31);
    for (i = 0; i < 25; i++) {
        char nome[30];
        sprintf(nome, "Aluno %d", 2300 + i);
        insereHash_Conta(ha, novoAluno(2300 + i, nome), &colisoes);
    }
    insereHash_Conta(ha, novoAluno(2331, "Bia"), &colisoes);
    insereHash_Conta(ha, novoAluno(2332, "Caio"), &colisoes);
    insereHash_Conta(ha, novoAluno(2362, "Duda"), &colisoes);
    printf("Colisoes: %d\n", colisoes);
    int mats[] = {2300, 2324, 2331, 2332, 2362, 2400};
    for (i = 0; i < 6; i++)
        printf("  %d -> hash %2d, posicao %2d\n", mats[i],
               chaveDivisao(mats[i], 31), buscaPos_EnderAberto(ha, mats[i]));

    /* ---------- Q6 ---------- */
    printf("\n===== Q6 =====\n");
    atribuiNotas(ha, 2301, 9, 8, 9.5, 10);
    atribuiNotas(ha, 2305, 6, 9, 5, 8);
    atribuiNotas(ha, 2331, 7, 8, 6, 9);
    atribuiNotas(ha, 2362, 3, 4, 5, 2);
    if (atribuiNotas(ha, 2400, 10, 10, 10, 10) == 0)
        printf("  2400 nao existe, notas nao atribuidas\n");
    if (buscaHash_EnderAberto(ha, 2331, &al))
        printf("  2331 %s: N1=%.1f N2=%.1f N3=%.1f N4=%.1f MF=%.2f\n",
               al.nome, al.N1, al.N2, al.N3, al.N4, al.MF);

    /* ---------- Q7 ---------- */
    printf("\n===== Q7 =====\n");
    relatorio(ha);

    /* ---------- Q8 ---------- */
    printf("\n===== Q8 =====\n");
    struct aluno *v = (struct aluno*) malloc(ha->qtd * sizeof(struct aluno));
    int n = hashParaVetor(ha, v);
    ordenaPorMedia(v, n);
    printf("Top 5 por media:\n");
    for (i = 0; i < 5 && i < n; i++)
        printf("  %do: %d %-10s MF=%.2f\n", i + 1, v[i].matricula, v[i].nome, v[i].MF);
    free(v);

    /* ---------- Q9 ---------- */
    printf("\n===== Q9 =====\n");
    printf("Remove 2331: %d\n", removeHash_EnderAberto(ha, 2331));
    printf("  2331 -> posicao %d\n", buscaPos_EnderAberto(ha, 2331));
    printf("  2332 -> posicao %d\n", buscaPos_EnderAberto(ha, 2332));
    printf("  2362 -> posicao %d\n", buscaPos_EnderAberto(ha, 2362));
    printf("  ocupadas: %d\n", ha->qtd);

    /* ---------- Q12 ---------- (usa a mesma tabela ha, ja com notas) */
    printf("\n===== Q12 =====\n");
    int ms[] = {2300, 2301, 2305, 2332, 2362};
    printf("Antes (matricula -> posicao):\n");
    for (i = 0; i < 5; i++)
        printf("  %d -> %2d\n", ms[i], buscaPos_EnderAberto(ha, ms[i]));
    printf("Reorganizados: %d | ocupadas: %d\n", reorganizaHash(ha), ha->qtd);
    printf("Depois (ordenado por media decrescente):\n");
    for (i = 0; i < 5; i++)
        printf("  %d -> %2d\n", ms[i], buscaPos_EnderAberto(ha, ms[i]));
    printf("  todos continuam achaveis? 2332: %s | 2362: %s\n",
           buscaHash_EnderAberto(ha, 2332, &al) ? "sim" : "NAO",
           buscaHash_EnderAberto(ha, 2362, &al) ? "sim" : "NAO");

    /* ---------- Q13 ---------- */
    printf("\n===== Q13 =====\n");
    Hash* grande = redimensionaHash(ha, 61);
    if (grande != NULL) ha = grande;
    printf("Nova tabela: %d posicoes, %d alunos\n", ha->TABLE_SIZE, ha->qtd);
    printf("Redimensionar para 10 (< qtd): %s\n",
           redimensionaHash(ha, 10) == NULL ? "recusado (NULL)" : "ERRO");
    for (i = 0; i < 5; i++)
        printf("  %d -> hash %2d, posicao %2d\n", ms[i],
               chaveDivisao(ms[i], 61), buscaPos_EnderAberto(ha, ms[i]));
    liberaHash(ha);

    Hash* hs = criaHash(31);           /* versao sem colisao */
    struct aluno a1 = novoAluno(2305, "Ana");
    int p = chaveDivisao(a1.matricula, 31);
    hs->itens[p] = (struct aluno*) malloc(sizeof(struct aluno));
    *(hs->itens[p]) = a1;
    hs->qtd++;
    int r1 = removeHash_SemColisao(hs, 2305);   /* 1: removeu */
    int r2 = removeHash_SemColisao(hs, 2305);   /* 0: ja nao existe */
    printf("\nSem colisao: remove 2305 = %d, remove de novo = %d, qtd = %d\n", r1, r2, hs->qtd);
    liberaHash(hs);

    /* ---------- Q3 ---------- */
    printf("\n===== Q3 =====\n");
    int chaves[] = {10, 17, 24, 5};
    printf("Linear:     "); simula(chaves, 4, 7, 1);
    printf("Quadratica: "); simula(chaves, 4, 7, 2);
    printf("Duplo hash: "); simula(chaves, 4, 7, 3);

    /* ---------- Q4 ---------- */
    printf("\n===== Q4 =====\n");
    Hash* hn = criaHash(31);
    char *nomes[] = {"Ana", "Bruno", "Carla", "Diego"};
    for (i = 0; i < 4; i++)
        insereHash_Nome(hn, novoAluno(2300 + i, nomes[i]));
    int pn = buscaHash_Nome(hn, "Carla", &al);
    printf("  Carla -> posicao %d, matricula %d\n", pn, al.matricula);
    printf("  Zeca  -> posicao %d\n", buscaHash_Nome(hn, "Zeca", &al));
    liberaHash(hn);

    /* ---------- Q5 ---------- */
    printf("\n===== Q5 =====\n");
    Hash* hm = criaHash(31);
    for (i = 0; i < 5; i++)
        printf("  %d -> divisao %2d | multiplicacao %2d (ficou em %2d)\n", 2300 + i,
               chaveDivisao(2300 + i, 31), chaveMultiplicacao(2300 + i, 31),
               insereHash_Mult(hm, novoAluno(2300 + i, "x")));
    liberaHash(hm);

    /* ---------- Q10 ---------- */
    printf("\n===== Q10 =====\n");
    HashP* hp = criaHashP(31);
    char texto[] = "o gato e o rato e o cao";
    char *w = strtok(texto, " ");
    while (w != NULL) {
        contaPalavra(hp, w);
        w = strtok(NULL, " ");
    }
    printf("  Distintas: %d\n", hp->qtd);
    printf("  o=%d e=%d gato=%d peixe=%d\n", buscaFreq(hp, "o"), buscaFreq(hp, "e"),
           buscaFreq(hp, "gato"), buscaFreq(hp, "peixe"));
    liberaHashP(hp);

    /* ---------- Q11 ---------- */
    printf("\n===== Q11 =====\n");
    HashL* hl = criaHashL(31);
    insereHashL(hl, novoAluno(2300, "Ana"));
    insereHashL(hl, novoAluno(2331, "Bia"));    /* mesma posicao 6 */
    insereHashL(hl, novoAluno(2362, "Duda"));   /* mesma posicao 6 */
    printf("  Lista da posicao 6: ");
    for (struct no *q = hl->itens[6]; q != NULL; q = q->prox)
        printf("%d -> ", q->dado.matricula);
    printf("NULL\n");
    printf("  busca 2331: %d | busca 2393: %d\n",
           buscaHashL(hl, 2331, &al), buscaHashL(hl, 2393, &al));
    liberaHashL(hl);

    return 0;
}
