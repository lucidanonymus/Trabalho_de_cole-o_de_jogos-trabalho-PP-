#include <stdio.h>
#include <string.h>

#define LIMITE 100
#define ARQ_ACERVO   "acervo.dat"
#define ARQ_DESEJOS  "desejos.dat"

/* ---- Registro de um jogo ---- */
typedef struct {
    int   id;
    char  nome[50];
    char  genero[30];
    int   trofeus;
    float nota;
    char  plataforma[30];
    char  status[20];
} RegistroJogo;

/* ------------------------------------------------------------
   Procura um jogo pelo id. Retorna a posicao ou -1 se nao achar.
   ------------------------------------------------------------ */
int localizarJogo(RegistroJogo *vet, int qtd, int id) {
    for (int i = 0; i < qtd; i++)
        if (vet[i].id == id) return i;
    return -1;
}

/* ------------------------------------------------------------
   Cadastra um jogo no vetor indicado (acervo ou desejos).
   ------------------------------------------------------------ */
void cadastrarJogo(RegistroJogo *vet, int *qtd, int ehAcervo) {
    if (*qtd >= LIMITE) {
        printf(">> Nao ha mais espaco!\n");
        return;
    }

    RegistroJogo *novo = &vet[*qtd];
    novo->id = *qtd + 1;

    printf("Nome do jogo: ");        scanf(" %49[^\n]", novo->nome);
    printf("Genero: ");              scanf(" %29[^\n]", novo->genero);
    printf("Plataforma: ");          scanf(" %29[^\n]", novo->plataforma);
    printf("Trofeus conquistados: ");scanf("%d", &novo->trofeus);
    printf("Nota (0 a 10): ");       scanf("%f", &novo->nota);

    if (ehAcervo) {
        printf("Status (Jogando/Zerado/Na fila): ");
        scanf(" %19[^\n]", novo->status);
    } else {
        strcpy(novo->status, "Desejado");
    }

    (*qtd)++;
    printf(">> Jogo guardado com o codigo %d!\n", novo->id);
}

/* ------------------------------------------------------------
   Mostra todos os jogos do vetor em formato de tabela.
   ------------------------------------------------------------ */
void mostrarJogos(RegistroJogo *vet, int qtd, const char *rotulo) {
    printf("\n==== %s (%d jogo(s)) ====\n", rotulo, qtd);
    if (qtd == 0) { printf("(nenhum jogo aqui)\n"); return; }

    printf("%-3s %-22s %-10s %-12s %-6s %-5s %-10s\n",
           "ID", "NOME", "GENERO", "PLATAFORMA", "TROF", "NOTA", "STATUS");
    for (int i = 0; i < qtd; i++) {
        printf("%-3d %-22s %-10s %-12s %-6d %-5.1f %-10s\n",
               vet[i].id, vet[i].nome, vet[i].genero,
               vet[i].plataforma, vet[i].trofeus,
               vet[i].nota, vet[i].status);
    }
}

/* ------------------------------------------------------------
   Exclui um jogo do vetor, puxando os seguintes uma posicao.
   ------------------------------------------------------------ */
void excluirJogo(RegistroJogo *vet, int *qtd) {
    if (*qtd == 0) { printf(">> Nada para excluir.\n"); return; }

    int id;
    printf("Codigo do jogo a excluir: ");
    scanf("%d", &id);

    int pos = localizarJogo(vet, *qtd, id);
    if (pos == -1) { printf(">> Codigo nao encontrado.\n"); return; }

    char resposta;
    printf("Excluir '%s'? (s/n): ", vet[pos].nome);
    scanf(" %c", &resposta);
    if (resposta != 's' && resposta != 'S') { printf("Cancelado.\n"); return; }

    for (int i = pos; i < *qtd - 1; i++)
        vet[i] = vet[i + 1];
    (*qtd)--;
    printf(">> Jogo excluido.\n");
}

/* ------------------------------------------------------------
   Passa um jogo da lista de desejos para o acervo.
   ------------------------------------------------------------ */
void transferirParaAcervo(RegistroJogo *desejos, int *qtdDesejos,
                          RegistroJogo *acervo,  int *qtdAcervo) {
    if (*qtdDesejos == 0) { printf(">> Lista de desejos vazia.\n"); return; }
    if (*qtdAcervo >= LIMITE) { printf(">> Acervo lotado.\n"); return; }

    mostrarJogos(desejos, *qtdDesejos, "LISTA DE DESEJOS");

    int id;
    printf("Codigo do jogo adquirido (0 cancela): ");
    scanf("%d", &id);
    if (id == 0) return;

    int pos = localizarJogo(desejos, *qtdDesejos, id);
    if (pos == -1) { printf(">> Codigo invalido.\n"); return; }

    RegistroJogo copia = desejos[pos];
    printf("Status no acervo (Jogando/Zerado/Na fila): ");
    scanf(" %19[^\n]", copia.status);
    copia.id = *qtdAcervo + 1;

    acervo[*qtdAcervo] = copia;
    (*qtdAcervo)++;

    for (int i = pos; i < *qtdDesejos - 1; i++)
        desejos[i] = desejos[i + 1];
    (*qtdDesejos)--;

    printf(">> '%s' agora faz parte do acervo!\n", copia.nome);
}

/* ------------------------------------------------------------
   Mostra um resumo dos numeros da colecao.
   ------------------------------------------------------------ */
void resumoGeral(RegistroJogo *acervo, int qtdAcervo,
                 RegistroJogo *desejos, int qtdDesejos) {
    int totalTrofeus = 0;
    float somaNotas = 0;

    for (int i = 0; i < qtdAcervo; i++) {
        totalTrofeus += acervo[i].trofeus;
        somaNotas += acervo[i].nota;
    }

    printf("\n==== RESUMO DA COLECAO ====\n");
    printf("Jogos no acervo : %d\n", qtdAcervo);
    printf("Jogos desejados : %d\n", qtdDesejos);
    printf("Total de trofeus: %d\n", totalTrofeus);

    if (qtdAcervo > 0)
        printf("Nota media      : %.1f\n", somaNotas / qtdAcervo);
    else
        printf("Nota media      : -\n");

    if (qtdAcervo > 0) {
        printf("\nJogos por plataforma:\n");
        for (int i = 0; i < qtdAcervo; i++) {
            int cont = 1, repetido = 0;
            for (int k = 0; k < i; k++)
                if (!strcmp(acervo[k].plataforma, acervo[i].plataforma))
                    { repetido = 1; break; }
            if (repetido) continue;
            for (int j = i + 1; j < qtdAcervo; j++)
                if (!strcmp(acervo[j].plataforma, acervo[i].plataforma))
                    cont++;
            printf("  %-12s : %d\n", acervo[i].plataforma, cont);
        }
    }
}

/* ------------------------------------------------------------
   Grava o vetor no arquivo (binario).
   ------------------------------------------------------------ */
void gravarArquivo(const char *nomeArq, RegistroJogo *vet, int qtd) {
    FILE *fp = fopen(nomeArq, "wb");
    if (!fp) { printf(">> Falha ao gravar %s\n", nomeArq); return; }
    fwrite(&qtd, sizeof(int), 1, fp);
    fwrite(vet, sizeof(RegistroJogo), qtd, fp);
    fclose(fp);
}

/* ------------------------------------------------------------
   Le o vetor do arquivo. Retorna quantos jogos carregou.
   ------------------------------------------------------------ */
int lerArquivo(const char *nomeArq, RegistroJogo *vet) {
    FILE *fp = fopen(nomeArq, "rb");
    if (!fp) return 0;
    int qtd = 0;
    fread(&qtd, sizeof(int), 1, fp);
    fread(vet, sizeof(RegistroJogo), qtd, fp);
    fclose(fp);
    return qtd;
}

/* ------------------------------------------------------------
   Programa principal.
   ------------------------------------------------------------ */
int main(void) {
    RegistroJogo acervo[LIMITE];
    RegistroJogo desejos[LIMITE];
    int qtdAcervo  = lerArquivo(ARQ_ACERVO,  acervo);
    int qtdDesejos = lerArquivo(ARQ_DESEJOS, desejos);
    int escolha;

    do {
        printf("\n########## MINHA COLECAO ##########\n");
        printf(" 1 - Cadastrar no acervo\n");
        printf(" 2 - Cadastrar na lista de desejos\n");
        printf(" 3 - Ver acervo\n");
        printf(" 4 - Ver lista de desejos\n");
        printf(" 5 - Transferir desejo para acervo\n");
        printf(" 6 - Excluir do acervo\n");
        printf(" 7 - Excluir da lista de desejos\n");
        printf(" 8 - Resumo geral\n");
        printf(" 0 - Encerrar\n");
        printf("###################################\n");
        printf("Sua escolha: ");

        if (scanf("%d", &escolha) != 1) {
            while (getchar() != '\n');
            escolha = -1;
        }

        switch (escolha) {
            case 1:
                cadastrarJogo(acervo, &qtdAcervo, 1);
                gravarArquivo(ARQ_ACERVO, acervo, qtdAcervo);
                break;
            case 2:
                cadastrarJogo(desejos, &qtdDesejos, 0);
                gravarArquivo(ARQ_DESEJOS, desejos, qtdDesejos);
                break;
            case 3:
                mostrarJogos(acervo, qtdAcervo, "ACERVO");
                break;
            case 4:
                mostrarJogos(desejos, qtdDesejos, "LISTA DE DESEJOS");
                break;
            case 5:
                transferirParaAcervo(desejos, &qtdDesejos,
                                     acervo, &qtdAcervo);
                gravarArquivo(ARQ_ACERVO,  acervo,  qtdAcervo);
                gravarArquivo(ARQ_DESEJOS, desejos, qtdDesejos);
                break;
            case 6:
                excluirJogo(acervo, &qtdAcervo);
                gravarArquivo(ARQ_ACERVO, acervo, qtdAcervo);
                break;
            case 7:
                excluirJogo(desejos, &qtdDesejos);
                gravarArquivo(ARQ_DESEJOS, desejos, qtdDesejos);
                break;
            case 8:
                resumoGeral(acervo, qtdAcervo, desejos, qtdDesejos);
                break;
            case 0:
                printf("Salvando e saindo...\n");
                break;
            default:
                printf(">> Escolha invalida!\n");
        }
    } while (escolha != 0);

    gravarArquivo(ARQ_ACERVO,  acervo,  qtdAcervo);
    gravarArquivo(ARQ_DESEJOS, desejos, qtdDesejos);
    return 0;
}
