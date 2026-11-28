#include <stdio.h>

 struct Jogo {
     char nome [50]
     char genero [30]
     char trofeus [100]
     char nota [4]

 };

int main (void) {
    int opcao;

   do {
       printf("====== Sistema de colecao de jogos====== \n");
       printf("[1] Adicionar a colecao\n");
       printf("[2] Adicionar futuras aquisicoes\n");
       printf("[3] Listar colecao\n");
       printf("[4] Listar futuras aquisicoes\n");
       printf("[5] Mover para > colecao \n");
       printf("[6] Excluir da colecao\n" );
       printf("[7] Excluir da lista de desejo \n");
       printf("[8] Estatisticas \n");
       printf("[0] Sair \n");
       printf ("======================================\n");
        printf ("Escolha uma opcao : \n");
      scanf ("%d", &opcao);

       switch (opcao) {
           case 1:
               break

               case 2:
               break

               case 3:
               break

               case 4:
               break


               case 5:
               break

               case 6:
               break

               case 7:
               break

               case 8:
               break

               case 0:
               break

       }
   }while (opcao != 0);

 return 0 ;
}
