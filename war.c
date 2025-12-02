// war.c - versão corrigida e simplificada
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Constantes
#define LIM_NOME 32
#define LIM_COR 12
#define LIM_OBJETIVO 120

typedef struct {
    char nome[LIM_NOME];
    char faccao[LIM_COR];
    int unidades;
} Regiao;

void limparEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void mostrarRegioes(Regiao *mapa, int qtd) {
    printf("=========== LISTA DE REGIÕES ===========\n");
    for (int i = 0; i < qtd; i++) {
        printf("%2d. %s (Facção: %s | Unidades: %d)\n",
               i + 1, mapa[i].nome, mapa[i].faccao, mapa[i].unidades);
    }
}

void cadastrarRegioes(Regiao *mapa, int qtd) {
    for (int i = 0; i < qtd; i++) {
        printf("Cadastro da %dª região:\n", i + 1);

        printf("Nome: ");
        fgets(mapa[i].nome, LIM_NOME, stdin);
        mapa[i].nome[strcspn(mapa[i].nome, "\n")] = '\0';

        printf("Facção: ");
        fgets(mapa[i].faccao, LIM_COR, stdin);
        mapa[i].faccao[strcspn(mapa[i].faccao, "\n")] = '\0';

        printf("Unidades: ");
        while (scanf("%d", &mapa[i].unidades) != 1 || mapa[i].unidades < 0) {
            printf("Valor inválido. Digite novamente: ");
            limparEntrada();
        }
        limparEntrada();
        printf("\n");
    }
}

// Objetivos simples
const char *objetivosFixos[] = {
    "Conquistar 3 regioes",
    "Conquistar 5 regioes",
    "Conquistar 1 regiao adicional"
};

void sortearObjetivo(char *dest, const char **lista, int n) {
    if (n <= 0) return;
    int idx = rand() % n;
    strncpy(dest, lista[idx], LIM_OBJETIVO - 1);
    dest[LIM_OBJETIVO - 1] = '\0';
}

void verObjetivo(const char *objetivo, const char *corJog) {
    (void)corJog; // atualmente nao usado, mantido para compatibilidade
    printf("\n== Objetivo Sorteado ==\n");
    printf("%s\n", objetivo);
}

// Checa objetivo do tipo "Conquistar N"
int checarObjetivo(const char *objetivo, Regiao *mapa, int qtd, const char *corJog) {
    int need = 0;
    if (sscanf(objetivo, "Conquistar %d", &need) == 1 && need > 0) {
        int count = 0;
        for (int i = 0; i < qtd; i++) {
            if (strcmp(mapa[i].faccao, corJog) == 0) count++;
        }
        return count >= need;
    }
    return 0;
}

// Batalha simples
void batalhar(Regiao *at, Regiao *df) {
    printf("\nBatalha: %s (U:%d) vs %s (U:%d)\n", at->nome, at->unidades, df->nome, df->unidades);
    if (at->unidades <= 1) {
        printf("Atacante nao tem unidades suficientes para atacar.\n");
        return;
    }
    int pa = at->unidades;
    int pd = df->unidades;
    if (pa > pd) {
        int move = pa / 2;
        if (move < 1) move = 1;
        df->unidades = pa - move;
        at->unidades = move;
        strncpy(df->faccao, at->faccao, LIM_COR - 1);
        df->faccao[LIM_COR - 1] = '\0';
        printf("Atacante venceu! %s toma controle de %s.\n", at->faccao, df->nome);
    } else {
        int lost = pa / 2;
        if (lost < 1) lost = 1;
        at->unidades = pa - lost;
        printf("Defensor resistiu. Atacante perdeu %d unidades.\n", lost);
    }
}

int main(void) {
    srand((unsigned)time(NULL));

    int total;
    printf("Quantas regioes no mapa? ");
    while (scanf("%d", &total) != 1 || total < 1) {
        printf("Valor invalido. Digite novamente: ");
        limparEntrada();
    }
    limparEntrada();

    Regiao *regioes = malloc(sizeof(Regiao) * total);
    if (!regioes) {
        fprintf(stderr, "Erro de alocacao.\n");
        return 1;
    }

    cadastrarRegioes(regioes, total);
    mostrarRegioes(regioes, total);

    // Monta lista de cores unicas
    char **jogs = NULL;
    int nj = 0;
    for (int i = 0; i < total; i++) {
        int existe = 0;
        for (int j = 0; j < nj; j++) if (strcmp(jogs[j], regioes[i].faccao) == 0) { existe = 1; break; }
        if (!existe) {
            char *s = malloc(LIM_COR);
            strncpy(s, regioes[i].faccao, LIM_COR - 1);
            s[LIM_COR - 1] = '\0';
            jogs = realloc(jogs, (nj + 1) * sizeof(char*));
            jogs[nj++] = s;
        }
    }

    printf("\nCores disponiveis:\n");
    for (int i = 0; i < nj; i++) printf("%d - %s\n", i + 1, jogs[i]);

    int op;
    do {
        printf("Escolha sua cor (numero): ");
        if (scanf("%d", &op) != 1) { limparEntrada(); op = 0; }
    } while (op < 1 || op > nj);
    limparEntrada();
    const char *corJog = jogs[op - 1];

    char objetivo[LIM_OBJETIVO];
    sortearObjetivo(objetivo, objetivosFixos, sizeof(objetivosFixos)/sizeof(objetivosFixos[0]));
    verObjetivo(objetivo, corJog);

    while (1) {
        printf("\n1 - Atacar\n2 - Verificar objetivo\n0 - Sair\n");
        int escolha;
        if (scanf("%d", &escolha) != 1) { limparEntrada(); continue; }
        limparEntrada();

        if (escolha == 0) break;
        if (escolha == 2) {
            verObjetivo(objetivo, corJog);
            if (checarObjetivo(objetivo, regioes, total, corJog)) printf("Objetivo cumprido!\n");
            else printf("Ainda não concluido.\n");
            continue;
        }
        if (escolha == 1) {
            mostrarRegioes(regioes, total);
            int a, d;
            printf("Atacante (numero): ");
            if (scanf("%d", &a) != 1) { limparEntrada(); continue; }
            limparEntrada();
            printf("Defensor (numero): ");
            if (scanf("%d", &d) != 1) { limparEntrada(); continue; }
            limparEntrada();

            if (a >= 1 && a <= total && d >= 1 && d <= total && a != d) {
                batalhar(&regioes[a-1], &regioes[d-1]);
                if (checarObjetivo(objetivo, regioes, total, corJog)) {
                    printf("\n*** OBJETIVO COMPLETO! Voce venceu! ***\n");
                    break;
                }
            } else printf("Indices invalidos.\n");
        }
    }

    for (int i = 0; i < nj; i++) free(jogs[i]);
    free(jogs);
    free(regioes);

    return 0;
*** End Patch#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


// *** Constantes ajustadas ***
#define LIM_NOME 32
#define LIM_COR 12
#define LIM_OBJETIVO 120


// Estrutura revisada de Região
typedef struct {
char nome[LIM_NOME];
char faccao[LIM_COR];
int unidades;
} Regiao;


void limparEntrada() {
int c;
while ((c = getchar()) != '
' && c != EOF) {}
}


void mostrarRegioes(Regiao *mapa, int qtd) {
printf("
=========== LISTA DE REGIÕES ===========
");
for (int i = 0; i < qtd; i++) {
printf("%2d. %s (Facção: %s | Unidades: %d)
",
i + 1, mapa[i].nome, mapa[i].faccao, mapa[i].unidades);
}
}


void cadastrarRegioes(Regiao *mapa, int qtd) {
for (int i = 0; i < qtd; i++) {
printf("Cadastro da %dª região:
", i + 1);


printf("Nome: ");
fgets(mapa[i].nome, LIM_NOME, stdin);
mapa[i].nome[strcspn(mapa[i].nome, "
")] = '
␀
';


printf("Facção: ");
fgets(mapa[i].faccao, LIM_COR, stdin);
mapa[i].faccao[strcspn(mapa[i].faccao, "
")] = '
␀
';


printf("Unidades: ");
while (scanf("%d", &mapa[i].unidades) != 1 || mapa[i].unidades < 1) {
printf("Valor inválido. Digite novamente: ");
limparEntrada();
}
limparEntrada();
printf("
");
}
}
const char *objetivos[] = {
if (!existe)
{
jogs = realloc(jogs, (nj + 1) * sizeof(char *));
jogs[nj] = duplicarTexto(regioes[i].exercito);
nj++;
}
}


printf("\nCores disponíveis:\n");
for (int i = 0; i < nj; i++)
printf("%d - %s\n", i + 1, jogs[i]);


int op;
printf("Escolha sua cor: ");
scanf("%d", &op);
limparEntrada();
const char *corJog = jogs[op - 1];


char *objetivo = malloc(LIM_OBJETIVO);
sortearObjetivo(objetivo, objetivosFixos, qtdObjetivos);
verObjetivo(objetivo, corJog);


while (1)
{
printf("\n1 - Atacar\n2 - Verificar objetivo\n0 - Sair\n");
int escolha;
scanf("%d", &escolha);
limparEntrada();


if (escolha == 0)
break;
if (escolha == 2)
{
verObjetivo(objetivo, corJog);
if (checarObjetivo(objetivo, regioes, total, corJog, jogs, nj))
printf("Objetivo cumprido!\n");
else
printf("Ainda não concluído.\n");
continue;
}
if (escolha == 1)
{
mostrarTerritorios(regioes, total);
int a, d;
printf("Atacante: ");
scanf("%d", &a);
limparEntrada();
printf("Defensor: ");
scanf("%d", &d);
limparEntrada();


if (a >= 1 && a <= total && d >= 1 && d <= total && a != d)
{
batalhar(&regioes[a - 1], &regioes[d - 1]);
if (checarObjetivo(objetivo, regioes, total, corJog, jogs, nj))
{
printf("\n*** OBJETIVO COMPLETO! Você venceu! ***\n");
break;
}
}
}
}


free(objetivo);
for (int i = 0; i < nj; i++)
free(jogs[i]);
free(jogs);
free(regioes);


return 0;
}