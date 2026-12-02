# Tabela Hash — resumo para a prova (ED2)

> Prova prática: a professora entrega um programa pronto e você **completa o `main`** ou **adapta uma função**.
> Este guia tem 3 partes: **teoria resumida**, **código da professora completo** e **questões estilo prova com gabarito**.

Todos os códigos foram compilados com `gcc -Wall -Wextra` e testados.

| Arquivo | Conteúdo |
|---|---|
| [`1_hash/hash_professora_COMPLETO.c`](1_hash/hash_professora_COMPLETO.c) | Código da professora com o `main` pronto |
| [`1_hash/hash_questoes_GABARITO.c`](1_hash/hash_questoes_GABARITO.c) | Gabarito de todas as questões da Parte 3 |
| [`1_hash/hash_template_PRATICAR.c`](1_hash/hash_template_PRATICAR.c) | Template com o `main` vazio, para treinar |

```bash
gcc arquivo.c -o programa && ./programa
```

## Sumário

1. [Teoria resumida](#1-teoria-resumida)
2. [Código da professora completo](#2-código-da-professora-completo)
3. [Questões estilo prova (com gabarito)](#3-questões-estilo-prova-com-gabarito)
4. [Cola final](#4-cola-final)

---

## 1. Teoria resumida

### 1.1 O que é

**Tabela hash** é um vetor onde a posição de cada elemento é **calculada a partir da chave**. Você não procura o elemento: você calcula onde ele está.

Pense num armário com 31 gavetas (0 a 30). Para guardar o aluno de matrícula 2305:

```
2305 % 31 = 11   →  guarda na gaveta 11
```

Para achar depois, faz **a mesma conta** e abre direto a gaveta 11.

| Termo | Significado |
|---|---|
| **Chave** | O dado usado na conta (matrícula, ou nome convertido em número) |
| **Função de hashing** | A conta que gera a posição (`chave % TABLE_SIZE`) |
| **Colisão** | Duas chaves diferentes na mesma posição. Ex.: `2305 % 31 = 11` e `2336 % 31 = 11` |
| **Tratamento de colisão** | O que fazer quando a posição já está ocupada |
| **Fator de carga** | `qtd / TABLE_SIZE` (quanto da tabela está ocupado) |

| Busca | Custo |
|---|---|
| Linear (vetor) | O(n) |
| Binária (vetor ordenado) | O(log n) |
| **Hash** | **O(1) na média**, O(n) no pior caso (tudo colide) |

**Desvantagem:** os dados ficam fora de ordem. Para listar ordenado, é preciso copiar para um vetor e ordenar.

### 1.2 A estrutura

```c
struct aluno {
    int matricula;
    char nome[30];
    float N1, N2, N3, N4, MF;
};

struct hash {
    int qtd, TABLE_SIZE;
    struct aluno **itens;   // vetor de PONTEIROS para aluno
};
typedef struct hash Hash;
```

**Por que `**itens`?** Porque `itens` é um **vetor de ponteiros**. Cada posição guarda `NULL` (vazia) ou o endereço de um aluno. Assim, uma posição vazia gasta só o tamanho de um ponteiro, e não uma struct inteira.

```
itens[0]  -> NULL
itens[1]  -> NULL
...
itens[11] -> [2305 | "Ana" | notas...]
itens[12] -> NULL
```

### 1.3 Criar e liberar

```c
Hash* criaHash(int TABLE_SIZE) {
    Hash* ha = (Hash*) malloc(sizeof(Hash));                       // 1. a struct
    if (ha != NULL) {
        int i;
        ha->TABLE_SIZE = TABLE_SIZE;
        ha->itens = (struct aluno**) malloc(TABLE_SIZE * sizeof(struct aluno*)); // 2. o vetor
        if (ha->itens == NULL) { free(ha); return NULL; }
        ha->qtd = 0;
        for (i = 0; i < ha->TABLE_SIZE; i++)                       // 3. tudo vazio
            ha->itens[i] = NULL;
    }
    return ha;
}

void liberaHash(Hash* ha) {
    if (ha != NULL) {
        int i;
        for (i = 0; i < ha->TABLE_SIZE; i++)   // 1. cada aluno
            if (ha->itens[i] != NULL)
                free(ha->itens[i]);
        free(ha->itens);                       // 2. o vetor
        free(ha);                              // 3. a struct
    }
}
```

> **Criar** = de fora para dentro (struct → vetor → NULL). **Liberar** = de dentro para fora (alunos → vetor → struct).

### 1.4 Funções de hashing

```c
// DIVISÃO (a mais usada): resto da divisão
int chaveDivisao(int chave, int TABLE_SIZE) {
    return (chave & 0x7FFFFFFF) % TABLE_SIZE;   // & 0x7FFFFFFF tira o sinal negativo
}

// MULTIPLICAÇÃO: parte fracionária de chave * A
int chaveMultiplicacao(int chave, int TABLE_SIZE) {
    float A = 0.6180339887;
    float val = chave * A;
    val = val - (int) val;           // fica só a parte depois da vírgula
    return (int) (TABLE_SIZE * val);
}

// DOBRA: mistura pedaços dos bits da chave com XOR
int chaveDobra(int chave, int TABLE_SIZE) {
    int num_bits = 10;
    int parte1 = chave >> num_bits;
    int parte2 = chave & (TABLE_SIZE - 1);
    return (parte1 ^ parte2);
}

// STRING -> INTEIRO (para usar o nome como chave)
int valorString(char *str) {
    int i, valor = 7;
    int tam = strlen(str);
    for (i = 0; i < tam; i++)
        valor = 31 * valor + (int) str[i];
    return valor;
}
```

- **Por que não só somar as letras?** `"cama"` e `"maca"` dariam a mesma soma e colidiriam. Multiplicando por 31 a cada letra, a posição da letra muda o resultado.
- Para usar o nome: `int pos = chaveDivisao(valorString(al.nome), ha->TABLE_SIZE);`
- **Tamanho da tabela:** use um **número primo** (31, 1021…) e evite potências de 2. Isso reduz colisões.
- **Hashing universal:** sorteia a função, `h(k) = ((a*k + b) % p) % TABLE_SIZE`.
- **Hashing perfeito:** nunca colide. **Imperfeito:** pode colidir.

### 1.5 Inserir e buscar SEM tratar colisão

```c
int insereHash_SemColisao(Hash* ha, struct aluno al) {
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE) return 0;   // inválida ou cheia
    int pos = chaveDivisao(al.matricula, ha->TABLE_SIZE);    // calcula a posição
    struct aluno* novo = (struct aluno*) malloc(sizeof(struct aluno));
    if (novo == NULL) return 0;
    *novo = al;                 // copia os dados para a memória nova
    ha->itens[pos] = novo;      // guarda o endereço na posição
    ha->qtd++;
    return 1;
}

// Versão que devolve a POSIÇÃO (-1 se não achou)
int buscaHash_Semcolisao(Hash* ha, int mat, struct aluno* al) {
    if (ha == NULL) return -1;
    int pos = chaveDivisao(mat, ha->TABLE_SIZE);
    if (ha->itens[pos] == NULL || ha->itens[pos]->matricula != mat)
        return -1;                 // vazia OU tem outro aluno lá
    *al = *(ha->itens[pos]);       // copia o aluno para quem chamou
    return pos;
}
```

> O teste `matricula != mat` é essencial: a posição pode estar ocupada por **outro** aluno que caiu no mesmo lugar.

### 1.6 Tratamento de colisão

#### Endereçamento aberto

Se a posição está ocupada, tenta outra posição **da própria tabela**. A tentativa `i` (0, 1, 2…) gera uma nova posição:

| Estratégia | Nova posição na tentativa `i` | Problema |
|---|---|---|
| Sondagem linear | `(pos + i) % TAM` → pos, pos+1, pos+2… | Agrupamento primário (blocos grandes ocupados) |
| Sondagem quadrática | `(pos + c1*i + c2*i*i) % TAM` | Agrupamento secundário (quem começa igual segue igual) |
| Duplo hash | `(H1 + i*H2) % TAM` | Melhor dos três; `H2` nunca pode ser 0 |

```c
int sondagemLinear(int pos, int i, int TABLE_SIZE) {
    return ((pos + i) & 0x7FFFFFFF) % TABLE_SIZE;
}

int sondagemQuadratica(int pos, int i, int TABLE_SIZE) {
    pos = pos + 2*i + 5*i*i;
    return ((pos & 0x7FFFFFFF) % TABLE_SIZE);
}

int duploHash(int H1, int chave, int i, int TABLE_SIZE) {
    int H2 = chaveDivisao(chave, TABLE_SIZE - 1) + 1;   // +1 garante H2 != 0
    return ((H1 + i*H2) & 0x7FFFFFFF) % TABLE_SIZE;
}
```

```c
int insereHash_EnderAberto(Hash* ha, struct aluno al) {
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE) return 0;
    int i, pos, newPos;
    pos = chaveDivisao(al.matricula, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {                 // até TAM tentativas
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);   // i = 0 → a própria pos
        if (ha->itens[newPos] == NULL) {                   // achou posição vazia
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

int buscaHash_EnderAberto(Hash* ha, int mat, struct aluno* al) {
    if (ha == NULL) return 0;
    int i, pos, newPos;
    pos = chaveDivisao(mat, ha->TABLE_SIZE);
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);   // MESMA sequência da inserção
        if (ha->itens[newPos] == NULL) return 0;           // vazia = não existe
        if (ha->itens[newPos]->matricula == mat) {         // é ele?
            *al = *(ha->itens[newPos]);
            return 1;
        }
    }
    return 0;
}
```

> A busca usa **exatamente a mesma sequência** de posições da inserção. Se encontrar `NULL`, para: se o aluno existisse, teria sido colocado ali.

Para trocar de estratégia, mude **só a linha do `newPos`** na inserção **e** na busca:

```c
newPos = sondagemQuadratica(pos, i, ha->TABLE_SIZE);
newPos = duploHash(pos, al.matricula, i, ha->TABLE_SIZE);   // na busca: duploHash(pos, mat, i, ...)
```

#### Encadeamento separado

Cada posição guarda o **início de uma lista encadeada**; quem colide entra na lista.

- Inserção O(1) (no início da lista); a busca percorre a lista daquela posição.
- Gasta mais memória (ponteiros), mas a tabela **nunca enche**.
- Endereçamento aberto gasta menos memória, mas faz mais cálculo e pode encher.

### 1.7 Bugs no código da professora (não copie!)

| Onde | Errado | Certo |
|---|---|---|
| `liberaHash` | `for (i = 0; ha->qtd; i++)` | `for (i = 0; i < ha->TABLE_SIZE; i++)` |
| `sondagemQuadratica` | `(pos & 0x7FFFFFFF % TABLE_SIZE)` | `((pos & 0x7FFFFFFF) % TABLE_SIZE)` (o `%` roda antes do `&`) |
| comentário da busca | `duploHash(pos, mat, ha->TABLE_SIZE)` | `duploHash(pos, mat, i, ha->TABLE_SIZE)` (faltou o `i`) |

---

## 2. Código da professora completo

### 2.1 Entenda os números antes de codar

- `2300 % 31 = 6` (porque 31 × 74 = 2294 e sobra 6). Então 2300 vai na posição 6, 2301 na 7, …, 2324 na 30.
- 25 matrículas seguidas numa tabela de 31 → **nenhuma colisão**. Sobram 31 − 25 = **6 livres**.
- "De 2300 até 2325" seriam 26 números; o enunciado diz **25 alunos**, então use 2300 a 2324 (`for (i = 0; i < 25; i++)`).
- **Pegadinha:** `2351 % 31 = 26`, que é a posição do 2320. A posição não está vazia, mas tem **outro aluno**. Por isso a busca precisa comparar a matrícula e retornar -1.
- **Por que alterar `ha->itens[pos]->N1` e não `al.N1`?** Porque `al` é uma **cópia**. Mudar a cópia não muda a tabela. Por isso a dica "altere a busca para retornar a posição".

### 2.2 Código (`1_hash/hash_professora_COMPLETO.c`)

```c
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
```

### 2.3 Saída

```
Posicoes livres: 31 | ocupadas: 0

Inserindo 25 alunos na tabela hash...
Posicoes livres: 6 | ocupadas: 25

Atribuindo as notas e calculando a média...

Consultando as notas...
Matricula 2301 (pos  7): N1=9.0 N2=8.0 N3=9.5 N4=10.0 MF=9.12
Matricula 2302 (pos  8): N1=0.0 N2=0.0 N3=0.0 N4=0.0 MF=0.00
Matricula 2305 (pos 11): N1=6.0 N2=9.0 N3=5.0 N4=8.0 MF=7.00
Matricula 2351: NAO encontrada

Memoria liberada.
```

> **"Documente todas as funções"**: escreva um comentário de 1 linha acima de cada função dizendo o que recebe, o que faz e o que retorna, como no código acima.

---

## 3. Questões estilo prova (com gabarito)

As provas anteriores (**APA01** e **1VA**, de árvores) seguiram o mesmo padrão: *programa pronto → você adapta*. A APA01 pediu "estrutura → vetor → ordenar"; a 1VA pediu "ler texto → contar frequência". As questões abaixo aplicam esse mesmo padrão à hash.

Todas usam as funções da Parte 2. **Tente fazer antes de abrir a resposta.** O gabarito completo, com um `main` que roda todas, está em [`1_hash/hash_questoes_GABARITO.c`](1_hash/hash_questoes_GABARITO.c).

| # | Tema | Chance |
|---|---|---|
| Q1 | Completar o `main` do template | ⭐⭐⭐ (é a Parte 2) |
| Q2 | Endereçamento aberto: posição + contar colisões | ⭐⭐⭐ |
| Q3 | Simulação no papel: linear × quadrática × duplo hash | ⭐⭐⭐ |
| Q4 | Usar o **nome** como chave | ⭐⭐ |
| Q5 | Trocar divisão por multiplicação | ⭐⭐ |
| Q6 | Atribuir notas pela tabela (com colisão) | ⭐⭐⭐ |
| Q7 | Imprimir a tabela + relatório (fator de carga, média, aprovados) | ⭐⭐ |
| Q8 | Hash → vetor ordenado por média (estilo APA01) | ⭐⭐⭐ |
| Q9 | Remover da tabela | ⭐ |
| Q10 | Frequência de palavras (estilo 1VA) | ⭐⭐⭐ |
| Q11 | Encadeamento separado | ⭐ |

---

### Q2 — Endereçamento aberto: devolver a posição e contar colisões

Crie uma tabela de 31 posições. Insira as matrículas 2300 a 2324 e depois **2331, 2332 e 2362** usando endereçamento aberto com sondagem linear.

a) Escreva `insereHash_Conta`, que conta quantos alunos **não** entraram na primeira tentativa (colisões).
b) Escreva `buscaPos_EnderAberto`, que devolve a **posição** do aluno (ou -1).
c) Imprima a posição de 2300, 2324, 2331, 2332, 2362 e 2400.

<details>
<summary><b>Resposta</b></summary>

```c
/* Igual a insereHash_EnderAberto, mas soma 1 em *colisoes quando i > 0. */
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
            if (i > 0) (*colisoes)++;     /* não entrou de primeira = colidiu */
            return 1;
        }
    }
    return 0;
}

/* Busca com endereçamento aberto que devolve a POSIÇÃO (ou -1). */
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
```

No `main`:

```c
int i, colisoes = 0;
struct aluno al;
Hash* ha = criaHash(31);
for (i = 0; i < 25; i++) {
    al.matricula = 2300 + i;
    sprintf(al.nome, "Aluno %d", al.matricula);
    al.N1 = al.N2 = al.N3 = al.N4 = al.MF = 0;
    insereHash_Conta(ha, al, &colisoes);
}
/* ... insere 2331, 2332, 2362 do mesmo jeito ... */
printf("Colisoes: %d\n", colisoes);

int mats[] = {2300, 2324, 2331, 2332, 2362, 2400};
for (i = 0; i < 6; i++)
    printf("%d -> hash %2d, posicao %2d\n", mats[i],
           chaveDivisao(mats[i], 31), buscaPos_EnderAberto(ha, mats[i]));
```

Saída:

```
Colisoes: 3
  2300 -> hash  6, posicao  6
  2324 -> hash 30, posicao 30
  2331 -> hash  6, posicao  0
  2332 -> hash  7, posicao  1
  2362 -> hash  6, posicao  2
  2400 -> hash 13, posicao -1
```

**Por quê?** As posições 6 a 30 estão ocupadas por 2300 a 2324. O 2331 cai na 6 e anda até dar a volta na 0. O 2332 cai na 7 e anda até a 1. O 2362 cai na 6 e anda até a 2. O 2400 cai na 13, anda, dá a volta, passa por 0, 1 e 2 e encontra `NULL` na 3, então **não existe**.

</details>

---

### Q3 — Simulação no papel

Tabela de **7 posições**, `h(k) = k % 7`. Insira, nesta ordem, **10, 17, 24, 5** e desenhe a tabela final usando:
a) sondagem linear `(pos + i) % 7`
b) sondagem quadrática da professora `(pos + 2i + 5i²) % 7`
c) duplo hash com `H2 = k % 6 + 1`

<details>
<summary><b>Resposta</b></summary>

Todas as chaves começam em `10 % 7 = 3`, `17 % 7 = 3`, `24 % 7 = 3`, `5 % 7 = 5`.

**a) Linear**
- 10 → 3
- 17 → 3 ocupada → **4**
- 24 → 3, 4 ocupadas → **5**
- 5 → 5 ocupada → **6**

**b) Quadrática** (`+2i+5i²`: i=1 soma 7, i=2 soma 24, i=3 soma 51)
- 10 → 3
- 17 → i=1: (3+7)%7 = 3 ocupada; i=2: (3+24)%7 = **6**
- 24 → i=1: 3; i=2: 6 ocupada; i=3: (3+51)%7 = **5**
- 5 → 5 ocupada; i=1: (5+7)%7 = 5; i=2: (5+24)%7 = **1**

> Com TAM = 7, a tentativa i=1 soma 7 e cai **no mesmo lugar**. É um bom exemplo de por que a escolha de c1, c2 e TAM importa.

**c) Duplo hash**
- 10 → 3
- 17 → H2 = 17%6+1 = 6; i=1: (3+6)%7 = **2**
- 24 → H2 = 24%6+1 = 1; i=1: (3+1)%7 = **4**
- 5 → 5 livre → **5**

```
posição:     0     1     2     3     4     5     6
Linear:    [ - ] [ - ] [ - ] [10 ] [17 ] [24 ] [ 5 ]
Quadrática:[ - ] [ 5 ] [ - ] [10 ] [ - ] [24 ] [17 ]
Duplo hash:[ - ] [ - ] [17 ] [10 ] [24 ] [ 5 ] [ - ]
```

Repare no **agrupamento primário** da linear: forma-se um bloco contínuo 3-4-5-6.

</details>

---

### Q4 — Usar o nome como chave

Altere a inserção e a busca com endereçamento aberto para usar o **nome** do aluno como chave (`valorString`). Insira Ana, Bruno, Carla e Diego; busque "Carla" e "Zeca".

<details>
<summary><b>Resposta</b></summary>

Mudam só **duas coisas**: o cálculo da chave e a comparação, que passa a usar `strcmp`, nunca `==`.

```c
int insereHash_Nome (Hash* ha, struct aluno al)
{
    if (ha == NULL || ha->qtd == ha->TABLE_SIZE)
        return 0;
    int i, newPos;
    int pos = chaveDivisao(valorString(al.nome), ha->TABLE_SIZE);   /* <- mudou */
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

/* Retorna a posição ou -1. */
int buscaHash_Nome (Hash* ha, char *nome, struct aluno* al)
{
    if (ha == NULL) return -1;
    int i, newPos;
    int pos = chaveDivisao(valorString(nome), ha->TABLE_SIZE);      /* <- mudou */
    for (i = 0; i < ha->TABLE_SIZE; i++) {
        newPos = sondagemLinear(pos, i, ha->TABLE_SIZE);
        if (ha->itens[newPos] == NULL) return -1;
        if (strcmp(ha->itens[newPos]->nome, nome) == 0) {          /* <- mudou */
            *al = *(ha->itens[newPos]);
            return newPos;
        }
    }
    return -1;
}
```

Saída:

```
  Carla -> posicao 5, matricula 2302
  Zeca  -> posicao -1
```

</details>

---

### Q5 — Trocar o método da divisão pelo da multiplicação

Altere `insereHash_EnderAberto` para usar `chaveMultiplicacao`. Compare as posições de 2300 a 2304 nos dois métodos.

<details>
<summary><b>Resposta</b></summary>

Muda **uma linha** (e a busca precisa mudar a mesma linha):

```c
int pos = chaveMultiplicacao(al.matricula, ha->TABLE_SIZE);   /* era chaveDivisao */
```

Saída:

```
  2300 -> divisao  6 | multiplicacao 14
  2301 -> divisao  7 | multiplicacao  2
  2302 -> divisao  8 | multiplicacao 22
  2303 -> divisao  9 | multiplicacao 10
  2304 -> divisao 10 | multiplicacao 29
```

Na divisão, chaves seguidas ficam em posições seguidas. Na multiplicação, elas se **espalham** pela tabela.

</details>

---

### Q6 — Atribuir notas pela tabela (com colisão)

Usando a tabela da Q2, escreva `atribuiNotas(ha, mat, n1, n2, n3, n4)`, que acha o aluno, grava as notas **na tabela** e calcula a MF. Retorna 1 se achou e 0 se não achou. Atribua:

| Matrícula | N1 | N2 | N3 | N4 |
|---|---|---|---|---|
| 2301 | 9 | 8 | 9.5 | 10 |
| 2305 | 6 | 9 | 5 | 8 |
| 2331 | 7 | 8 | 6 | 9 |
| 2362 | 3 | 4 | 5 | 2 |
| 2400 | 10 | 10 | 10 | 10 |

<details>
<summary><b>Resposta</b></summary>

```c
/* Acha o aluno e altera as notas DENTRO da tabela. Retorna 1 se achou, 0 se não. */
int atribuiNotas (Hash* ha, int mat, float n1, float n2, float n3, float n4)
{
    int pos = buscaPos_EnderAberto(ha, mat);    /* da Q2 */
    if (pos == -1) return 0;
    ha->itens[pos]->N1 = n1;
    ha->itens[pos]->N2 = n2;
    ha->itens[pos]->N3 = n3;
    ha->itens[pos]->N4 = n4;
    ha->itens[pos]->MF = (n1 + n2 + n3 + n4) / 4.0;   /* 4.0, não 4 */
    return 1;
}
```

```c
atribuiNotas(ha, 2301, 9, 8, 9.5, 10);
atribuiNotas(ha, 2305, 6, 9, 5, 8);
atribuiNotas(ha, 2331, 7, 8, 6, 9);
atribuiNotas(ha, 2362, 3, 4, 5, 2);
if (atribuiNotas(ha, 2400, 10, 10, 10, 10) == 0)
    printf("2400 nao existe, notas nao atribuidas\n");
```

Saída (conferindo o 2331 com `buscaHash_EnderAberto`):

```
  2400 nao existe, notas nao atribuidas
  2331 Bia: N1=7.0 N2=8.0 N3=6.0 N4=9.0 MF=7.50
```

</details>

---

### Q7 — Imprimir a tabela + relatório

Escreva `relatorio(ha)`, que imprime cada posição (`pos: matrícula nome MF` ou `(vazia)`) e, no fim: ocupadas, **fator de carga**, **média da turma** e quantos estão **aprovados** (MF ≥ 6).

<details>
<summary><b>Resposta</b></summary>

```c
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
           ha->qtd, ha->TABLE_SIZE, (float) ha->qtd / ha->TABLE_SIZE);   /* cast! */
    if (ha->qtd > 0)
        printf("  Media da turma: %.2f | aprovados: %d\n", soma / ha->qtd, aprovados);
}
```

Saída (tabela da Q2 + notas da Q6, resumida):

```
   0: 2331  Bia          MF=7.50
   1: 2332  Caio         MF=0.00
   2: 2362  Duda         MF=3.50
   3: (vazia)
   4: (vazia)
   5: (vazia)
   6: 2300  Aluno 2300   MF=0.00
   7: 2301  Aluno 2301   MF=9.12
  ...
  11: 2305  Aluno 2305   MF=7.00
  ...
  30: 2324  Aluno 2324   MF=0.00
  Ocupadas: 28 de 31 | fator de carga: 0.90
  Media da turma: 0.97 | aprovados: 3
```

> **Cuidado:** `ha->qtd / ha->TABLE_SIZE` sem o `(float)` é divisão inteira e dá **0**.

</details>

---

### Q8 — Hash → vetor ordenado por média (estilo APA01)

Copie todos os alunos da tabela para um vetor alocado dinamicamente, ordene por **MF decrescente** (empate: matrícula crescente) e imprima o top 5.

<details>
<summary><b>Resposta</b></summary>

```c
/* Copia só as posições não-NULL para v. Retorna quantos copiou. */
int hashParaVetor (Hash* ha, struct aluno *v)
{
    int i, n = 0;
    for (i = 0; i < ha->TABLE_SIZE; i++)
        if (ha->itens[i] != NULL)
            v[n++] = *(ha->itens[i]);
    return n;
}

/* Bubble sort por MF decrescente; empate -> matrícula crescente. */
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
```

```c
struct aluno *v = (struct aluno*) malloc(ha->qtd * sizeof(struct aluno));
int n = hashParaVetor(ha, v);
ordenaPorMedia(v, n);
for (i = 0; i < 5 && i < n; i++)
    printf("%do: %d %-10s MF=%.2f\n", i + 1, v[i].matricula, v[i].nome, v[i].MF);
free(v);
```

Saída:

```
  1o: 2301 Aluno 2301 MF=9.12
  2o: 2331 Bia        MF=7.50
  3o: 2305 Aluno 2305 MF=7.00
  4o: 2362 Duda       MF=3.50
  5o: 2300 Aluno 2300 MF=0.00
```

> Para ordem **crescente**, troque `<` por `>` na comparação de MF.

</details>

---

### Q9 — Remover da tabela

a) Escreva `removeHash_SemColisao(ha, mat)`.
b) Escreva `removeHash_EnderAberto(ha, mat)`. Depois de remover 2331 da tabela da Q2, o 2332 e o 2362 **ainda precisam ser encontrados**.

<details>
<summary><b>Resposta</b></summary>

**a)** Sem colisão é simples: libera a memória, coloca `NULL` e diminui `qtd`.

```c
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
```

**b)** Com endereçamento aberto existe uma armadilha. Se você só colocar `NULL` na posição 0 (onde estava o 2331), a busca do 2362 sai da 6, anda até a 0, encontra `NULL` e **desiste**, mesmo o 2362 estando na posição 2.

A solução é, depois de abrir o buraco, **tirar e reinserir** os alunos que vêm logo depois, até o próximo `NULL`:

```c
int removeHash_EnderAberto (Hash* ha, int mat)
{
    int pos = buscaPos_EnderAberto(ha, mat);
    if (pos == -1) return 0;
    free(ha->itens[pos]);
    ha->itens[pos] = NULL;
    ha->qtd--;

    int i = (pos + 1) % ha->TABLE_SIZE;
    while (ha->itens[i] != NULL) {
        struct aluno tmp = *(ha->itens[i]);   /* guarda uma cópia */
        free(ha->itens[i]);
        ha->itens[i] = NULL;
        ha->qtd--;
        insereHash_EnderAberto(ha, tmp);      /* reinsere no lugar certo */
        i = (i + 1) % ha->TABLE_SIZE;
    }
    return 1;
}
```

Saída:

```
Remove 2331: 1
  2331 -> posicao -1
  2332 -> posicao 0
  2362 -> posicao 1
  ocupadas: 27
```

> **Teoria:** outra solução é marcar a posição como **"removida"** (diferente de `NULL`): a busca continua passando por ela, e a inserção pode reaproveitá-la.

</details>

---

### Q10 — Frequência de palavras (estilo 1VA)

Use uma tabela hash de `struct palavra { char texto[30]; int freq; }` para contar as palavras de `"o gato e o rato e o cao"`. Se a palavra já existe, `freq++`; se não existe, insere com `freq = 1`. Escreva também `buscaFreq`.

<details>
<summary><b>Resposta</b></summary>

```c
struct palavra {
    char texto[30];
    int freq;
};
typedef struct {
    int qtd, TABLE_SIZE;
    struct palavra **itens;
} HashP;
/* criaHashP e liberaHashP: iguais a criaHash/liberaHash, trocando aluno por palavra */

/* Busca e inserção num laço só. */
int contaPalavra (HashP* hp, char *w)
{
    int pos = chaveDivisao(valorString(w), hp->TABLE_SIZE);
    for (int i = 0; i < hp->TABLE_SIZE; i++) {
        int np = sondagemLinear(pos, i, hp->TABLE_SIZE);
        if (hp->itens[np] == NULL) {                       /* não existe: insere */
            struct palavra* novo = (struct palavra*) malloc(sizeof(struct palavra));
            if (novo == NULL) return 0;
            strcpy(novo->texto, w);                        /* string: strcpy */
            novo->freq = 1;
            hp->itens[np] = novo;
            hp->qtd++;
            return 1;
        }
        if (strcmp(hp->itens[np]->texto, w) == 0) {        /* já existe: conta */
            hp->itens[np]->freq++;
            return 1;
        }
    }
    return 0;                                              /* tabela cheia */
}

/* Retorna a frequência (0 se não aparece). */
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
```

No `main`, separando as palavras com `strtok`:

```c
HashP* hp = criaHashP(31);
char texto[] = "o gato e o rato e o cao";
char *w = strtok(texto, " ");
while (w != NULL) {
    contaPalavra(hp, w);
    w = strtok(NULL, " ");
}
printf("Distintas: %d\n", hp->qtd);
printf("o=%d e=%d gato=%d peixe=%d\n", buscaFreq(hp, "o"), buscaFreq(hp, "e"),
       buscaFreq(hp, "gato"), buscaFreq(hp, "peixe"));
liberaHashP(hp);
```

Saída:

```
  Distintas: 5
  o=3 e=2 gato=1 peixe=0
```

**Variação lendo de arquivo** (como na 1VA):

```c
FILE *f = fopen("texto.txt", "r");
if (f == NULL) { printf("Erro ao abrir\n"); return 1; }
char palavra[30];
while (fscanf(f, "%29s", palavra) == 1) {
    for (int i = 0; palavra[i]; i++) palavra[i] = tolower(palavra[i]);   /* #include <ctype.h> */
    contaPalavra(hp, palavra);
}
fclose(f);
```

Para listar ordenado por frequência, junte com a Q8: copie para um vetor de `struct palavra` e ordene por `freq`. A versão completa está em [`4_simulado/q1_hash_GABARITO.c`](4_simulado/q1_hash_GABARITO.c).

</details>

---

### Q11 — Encadeamento separado

Implemente uma hash em que cada posição guarda uma **lista encadeada** de alunos. Insira 2300, 2331 e 2362 (todos caem na posição 6), imprima a lista da posição 6 e busque 2331 e 2393.

<details>
<summary><b>Resposta</b></summary>

```c
struct no {
    struct aluno dado;
    struct no *prox;
};
typedef struct {
    int qtd, TABLE_SIZE;
    struct no **itens;      /* cada posição = início de uma lista */
} HashL;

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

/* Insere no INÍCIO da lista da posição: O(1). Nunca "enche". */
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

/* Percorre só a lista da posição calculada. */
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

/* Libera cada lista nó por nó, depois o vetor e a struct. */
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
```

Saída:

```
  Lista da posicao 6: 2362 -> 2331 -> 2300 -> NULL
  busca 2331: 1 | busca 2393: 0
```

O último inserido fica na frente, porque a inserção é no início da lista.

</details>

---

## 4. Cola final

### Se lembrar só de 3 coisas

1. `pos = chave % TABLE_SIZE`
2. A busca usa **a mesma conta e a mesma sondagem** da inserção e **confere a chave**.
3. Altere `ha->itens[pos]->campo`, **nunca** a cópia `al`.

### Receitas (escreva de memória)

| Função | Passos |
|---|---|
| `criaHash` | malloc struct → malloc vetor de ponteiros → laço pondo `NULL`, `qtd = 0` |
| `liberaHash` | laço `free` nos não-NULL → `free(itens)` → `free(ha)` |
| insere (aberto) | `pos = hash(chave)` → laço `i`: `newPos = sondagem(pos, i)`; se `NULL`: malloc, copia, guarda, `qtd++`, return 1 → return 0 |
| busca (aberto) | `pos = hash(mat)` → laço `i`: `newPos`; se `NULL` return 0; se a matrícula bate, copia e return 1 → return 0 |
| hash → vetor | laço na tabela, `v[n++] = *(ha->itens[i])` nos não-NULL → ordena |

### Erros que mais tiram ponto

1. Esquecer o `malloc` do aluno novo antes de `*novo = al;` → crash.
2. Alterar a cópia (`al.N1 = 6`) em vez da tabela (`ha->itens[pos]->N1 = 6`).
3. Buscar só olhando se `itens[pos] != NULL`, sem comparar a matrícula (falha no caso 2351).
4. Usar função de hash ou sondagem diferente na busca e na inserção.
5. `liberaHash` com `for (i = 0; ha->qtd; i++)` (bug da professora).
6. Sondagem quadrática sem parênteses: o certo é `(pos & 0x7FFFFFFF) % TAM`.
7. Comparar string com `==` → use `strcmp(a, b) == 0`. Copiar string com `=` → use `strcpy`.
8. `%d` para `float` no `printf` → imprime lixo. Notas são `float` → `%.1f`.
9. Média com divisão inteira: `(6+9+5+8)/4` → use `/ 4.0`.
10. Fator de carga sem cast: `qtd / TAM` dá 0 → use `(float) qtd / TAM`.

### Teoria que pode cair em questão curta

- **Por que tamanho primo?** Reduz colisões quando a função é simples (divisão).
- **Por que vetor de ponteiros?** Posições vazias gastam pouco (só o ponteiro).
- **Pior caso do hash:** O(n), quando tudo colide.
- **Linear** → agrupamento primário; **quadrática** → agrupamento secundário; **duplo hash** → o melhor dos três.
- **Encadeamento separado:** uma lista em cada posição; usa mais memória e não tem limite de elementos.
- **Endereçamento aberto:** usa menos memória, faz mais cálculo e pode encher (`qtd == TABLE_SIZE`).
- **Remover com endereçamento aberto:** não basta colocar `NULL` (quebra a busca); reinsira o grupo seguinte ou marque como "removido".

> **Truque de prova prática:** compile a cada 5–10 linhas. Um erro de compilação no fim, com 80 linhas escritas, é o que mais toma tempo.
