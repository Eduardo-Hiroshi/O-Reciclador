
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

#include "menu.h"
#include "cenarios.h"
<<<<<<< HEAD
#include "sprites.h"
=======
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1

#define LARGURA 800
#define ALTURA 600
#define FPS 60.0

#define MAX_LIXOS 6
#define ACERTOS_PARA_PROXIMA_FASE 10

typedef struct {
    float x, y;
    float vel;
    int tipo;
} Lixo;


/* Sorteia posicao, velocidade e tipo de um lixo */

static void sortearLixo(Lixo* l, float yInicial)
{
    l->x = 50 + rand() % (LARGURA - 100);
    l->y = yInicial;
    l->vel = 2 + rand() % 3;
    l->tipo = rand() % TOTAL_CENARIOS;
}


/* Define o lixo correto de cada fase */

static int tipoCorretoDaFase(int fase)
{
    switch (fase) {

    case 1:
        return CENARIO_PAPEL;

    case 2:
        return CENARIO_PLASTICO;

    case 3:
        return CENARIO_VIDRO;

    case 4:
        return CENARIO_METAL;

    default:
        return CENARIO_PAPEL;
    }
}


/* Retorna o nome do lixo da fase */

static const char* nomeLixoDaFase(int fase)
{
    switch (fase) {

    case 1:
        return "Papel";

    case 2:
        return "Plastico";

    case 3:
        return "Vidro";

    case 4:
        return "Metal";

    default:
        return "Papel";
    }
}


/* Descobre qual lixeira corresponde ao tipo de lixo */

static int indiceLixeiraDoTipo(int tipo)
{
    switch (tipo) {

    case CENARIO_PAPEL:
        return 0;

    case CENARIO_PLASTICO:
        return 1;

    case CENARIO_VIDRO:
        return 2;

    case CENARIO_METAL:
        return 3;

    default:
        return -1;
    }
}


int main(void)
{
    /* 1. Inicializacao */

    if (!al_init()) {
        fprintf(stderr, "Falha ao iniciar Allegro.\n");
        return 1;
    }

    if (!al_install_keyboard() ||
        !al_init_primitives_addon() ||
        !al_init_font_addon()) {

        fprintf(stderr, "Falha ao iniciar modulos.\n");
        return 1;
    }


    /* 2. Criacao dos recursos */

    ALLEGRO_DISPLAY* janela = al_create_display(LARGURA, ALTURA);
    ALLEGRO_TIMER* timer = al_create_timer(1.0 / FPS);
    ALLEGRO_EVENT_QUEUE* fila = al_create_event_queue();
    ALLEGRO_FONT* fonte = al_create_builtin_font();

    if (!janela || !timer || !fila || !fonte) {

        fprintf(stderr, "Falha ao criar recursos.\n");
        return 1;
    }

    if (!cenariosCarregar()) {
        return 1;
    }

<<<<<<< HEAD
    if (!spritesCarregar()) {
        return 1;
    }

=======
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1
    al_set_window_title(janela, "O Reciclador");

    al_register_event_source(fila, al_get_display_event_source(janela));
    al_register_event_source(fila, al_get_timer_event_source(timer));
    al_register_event_source(fila, al_get_keyboard_event_source());

    srand((unsigned int)time(NULL));


    /* 3. Estados do jogo */

    int estadoJogo = MENU;
    int opcaoMenu = 0;
    int cenarioAtual = CENARIO_PAPEL;

    int fase = 1;
    int cenarioAtual = CENARIO_PAPEL;

    bool teclas[ALLEGRO_KEY_MAX] = { false };

    bool rodando = true;
    bool redesenhar = true;
    bool pulou = false;
    bool colocarLixo = false;
<<<<<<< HEAD
    bool soltarLixo = false;
=======
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1
    bool reiniciar = false;


    /* 4. Personagem */

    const float TAM = 40.0f;
    const float VEL = 4.0f;

    float pisoY = 550.0f;

    float x = LARGURA / 2.0f;
    float y = pisoY - TAM / 2;

    float velocidadeY = 0;
    float gravidade = 0.5f;
    float forcaPulo = -11.0f;

    bool noChao = true;

<<<<<<< HEAD
    bool olhandoEsquerda = false;


    /* 5. Lixos */
=======
    /* 5. Lixo caindo */

    float lixoX = 400;
    float lixoY = -40;
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1

    float lixoLargura = 40;
    float lixoAltura = 40;

    Lixo lixos[MAX_LIXOS];

    for (int i = 0; i < MAX_LIXOS; i++) {

        sortearLixo(
            &lixos[i],
            -lixoAltura - i * 120.0f
        );
    }

    int lixoCarregado = -1;


    /* 6. Lixeiras */

    float lixeiraX[4] = { 28, 127, 586, 682 };

    float lixeiraY = 440;
    float lixeiraLargura = 90;
    float lixeiraAltura = 110;


    /* 7. Pontuacao e progresso */

    bool carregando = false;

    /* Lixeiras Onde coloca o lixo */

    float lixeiraX[4] = { 28, 127, 586, 682 };
    float lixeiraY = 440;
    float lixeiraLargura = 90;
    float lixeiraAltura = 110;

    /* Lixeira certa de cada cenario (papel, plastico, vidro, metal) */

    int lixeiraCerta[4] = { 0, 1, 3, 2 };


    /* pontuacao */

    int pontuacao = 0;
    int acertosNaFase = 0;

<<<<<<< HEAD
    int tipoLixoCorreto = tipoCorretoDaFase(fase);


    /* 8. Vidas */
=======
    /* 6. Vidas */
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1

    int vidas = 3;
    int tempoProtecao = 0;

<<<<<<< HEAD

    /* 9. Inimigo */
=======
    /* 7. Inimigo */
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1

    float inimigoX = 100;
    float inimigoY = pisoY - 40;
    float inimigoTAM = 40;

    float velocidadeInimigo = 2;
    int direcaoInimigo = 1;

<<<<<<< HEAD

    /* 10. Loop principal */
=======
    /* 8. Loop principal */
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1

    al_start_timer(timer);

    while (rodando) {

        ALLEGRO_EVENT ev;

        al_wait_for_event(fila, &ev);

        switch (ev.type) {

        case ALLEGRO_EVENT_DISPLAY_CLOSE:

            rodando = false;
            break;


            /* TECLAS PRESSIONADAS */

        case ALLEGRO_EVENT_KEY_DOWN:

            teclas[ev.keyboard.keycode] = true;


            /* MENU */

            if (estadoJogo == MENU) {

                if (ev.keyboard.keycode == ALLEGRO_KEY_UP) {

                    opcaoMenu--;

                    if (opcaoMenu < 0)
                        opcaoMenu = 2;
                }

                if (ev.keyboard.keycode == ALLEGRO_KEY_DOWN) {

                    opcaoMenu++;

                    if (opcaoMenu > 2)
                        opcaoMenu = 0;
                }

                if (ev.keyboard.keycode == ALLEGRO_KEY_ENTER) {

                    if (opcaoMenu == 0) {

                        if (vidas <= 0)
                            reiniciar = true;

                        estadoJogo = JOGANDO;
                    }

                    else if (opcaoMenu == 1) {

                        estadoJogo = CONFIGURACOES;
                    }

                    else if (opcaoMenu == 2) {

                        rodando = false;
                    }
                }

                if (ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {

                    rodando = false;
                }
            }


            /* CONFIGURACOES */

            else if (estadoJogo == CONFIGURACOES) {

                if (ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE ||
                    ev.keyboard.keycode == ALLEGRO_KEY_ENTER) {

                    estadoJogo = MENU;
                }
            }


            /* JOGO */

            else if (estadoJogo == JOGANDO) {


                if (ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {

                    estadoJogo = MENU;
<<<<<<< HEAD

                    pulou = false;
                    colocarLixo = false;
                    soltarLixo = false;
                }

                /* Pular */
=======
                    pulou = false;
                    colocarLixo = false;
                }

                /* Seta para cima: pular */
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1

                if (ev.keyboard.keycode == ALLEGRO_KEY_UP) {

                    pulou = true;
<<<<<<< HEAD
                }

                /* Depositar lixo */

                if (ev.keyboard.keycode == ALLEGRO_KEY_SPACE) {

                    colocarLixo = true;
                }

                /* SOLTAR LIXO COM A TECLA C */

                if (ev.keyboard.keycode == ALLEGRO_KEY_C) {

                    soltarLixo = true;
=======
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1
                }

                /* ESPACO: soltar o lixo */

                if (ev.keyboard.keycode == ALLEGRO_KEY_SPACE) {

                    colocarLixo = true;
                }

                if (ev.keyboard.keycode == ALLEGRO_KEY_1) cenarioAtual = CENARIO_PAPEL;
                if (ev.keyboard.keycode == ALLEGRO_KEY_2) cenarioAtual = CENARIO_PLASTICO;
                if (ev.keyboard.keycode == ALLEGRO_KEY_3) cenarioAtual = CENARIO_VIDRO;
                if (ev.keyboard.keycode == ALLEGRO_KEY_4) cenarioAtual = CENARIO_METAL;
            }


            /* GAME OVER */

            else if (estadoJogo == GAME_OVER) {

                if (ev.keyboard.keycode == ALLEGRO_KEY_R) {

                    reiniciar = true;
                }

                if (ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {

                    estadoJogo = MENU;
                }
            }

            redesenhar = true;

            break;


            /* TECLAS SOLTAS */

        case ALLEGRO_EVENT_KEY_UP:

            teclas[ev.keyboard.keycode] = false;

            break;


            /* ATUALIZACAO DO JOGO */

        case ALLEGRO_EVENT_TIMER: {

            if (estadoJogo == JOGANDO || estadoJogo == GAME_OVER) {


                /* REINICIAR PARTIDA */

                if (reiniciar) {

                    x = LARGURA / 2.0f;
                    y = pisoY - TAM / 2;

                    velocidadeY = 0;

                    noChao = true;
<<<<<<< HEAD

                    pulou = false;
                    colocarLixo = false;
                    soltarLixo = false;

                    lixoCarregado = -1;
=======
                    pulou = false;
                    colocarLixo = false;
                    carregando = false;
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1

                    vidas = 3;
                    pontuacao = 0;

                    fase = 1;
                    acertosNaFase = 0;

                    tipoLixoCorreto = tipoCorretoDaFase(fase);
                    cenarioAtual = tipoLixoCorreto;

                    tempoProtecao = 0;

                    olhandoEsquerda = false;

                    for (int i = 0; i < MAX_LIXOS; i++) {

                        sortearLixo(
                            &lixos[i],
                            -lixoAltura - i * 120.0f
                        );
                    }

                    inimigoX = 100;
                    direcaoInimigo = 1;

                    for (int i = 0; i < ALLEGRO_KEY_MAX; i++) {

                        teclas[i] = false;
                    }

                    estadoJogo = JOGANDO;

                    reiniciar = false;
                }


                if (estadoJogo == JOGANDO) {

<<<<<<< HEAD

                    /* MOVIMENTO HORIZONTAL */

                    if (teclas[ALLEGRO_KEY_LEFT]) {
=======
                    /* Movimento horizontal */
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1

                        x -= VEL;
                        olhandoEsquerda = true;
                    }

                    if (teclas[ALLEGRO_KEY_RIGHT]) {

                        x += VEL;
                        olhandoEsquerda = false;
                    }


                    /* LIMITES DA TELA */

                    if (x < TAM / 2)
                        x = TAM / 2;

                    if (x > LARGURA - TAM / 2)
                        x = LARGURA - TAM / 2;


<<<<<<< HEAD
                    /* PULO */

                    if (pulou && noChao) {

=======
                    if (pulou && noChao) {
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1
                        velocidadeY = forcaPulo;
                        noChao = false;
                    }

                    pulou = false;


<<<<<<< HEAD
                    /* GRAVIDADE */
=======

                    /* Gravidade */
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1

                    y += velocidadeY;
                    velocidadeY += gravidade;

                    noChao = false;


                    /* POUSAR NO CHAO */

                    if (y + TAM / 2 >= pisoY) {

                        y = pisoY - TAM / 2;

                        velocidadeY = 0;
                        noChao = true;
                    }

<<<<<<< HEAD

                    /* ATUALIZACAO DOS LIXOS */

                    for (int i = 0; i < MAX_LIXOS; i++) {

                        if (i == lixoCarregado)
                            continue;

                        lixos[i].y += lixos[i].vel;

                        if (lixos[i].y > ALTURA) {

                            sortearLixo(&lixos[i], -lixoAltura);
                        }
                    }


                    /* PEGAR LIXO */

                    if (lixoCarregado == -1) {

                        for (int i = 0; i < MAX_LIXOS; i++) {

                            if (x - TAM / 2 < lixos[i].x + lixoLargura &&
                                x + TAM / 2 > lixos[i].x &&
                                y - TAM / 2 < lixos[i].y + lixoAltura &&
                                y + TAM / 2 > lixos[i].y) {

                                lixoCarregado = i;

                                break;
=======
                    /* Atualizacao do lixo (so cai se ninguem estiver carregando) */

                    if (!carregando) {

                        lixoY += velocidadeLixo;

                        if (lixoY > ALTURA) {

                            lixoY = -lixoAltura;
                            lixoX = 50 + rand() % (LARGURA - 100);
                        }
                    }

                    /* Colocar lixo na lixeira (ESPACO) */

                    if (colocarLixo && carregando) {

                        int certa = lixeiraCerta[cenarioAtual];

                        /* Encostou na lixeira certa: ganha ponto */

                        if (x - TAM / 2 < lixeiraX[certa] + lixeiraLargura &&
                            x + TAM / 2 > lixeiraX[certa] &&
                            y - TAM / 2 < lixeiraY + lixeiraAltura &&
                            y + TAM / 2 > lixeiraY) {

                            pontuacao++;
                            cenarioAtual = (pontuacao / 10) % TOTAL_CENARIOS;

                            carregando = false;

                            lixoY = -lixoAltura;
                            lixoX = 50 + rand() % (LARGURA - 100);
                        }

                        /* Senao, se encostou em outra lixeira: perde 1 vida */

                        else {

                            for (int i = 0; i < 4; i++) {

                                if (i != certa &&
                                    x - TAM / 2 < lixeiraX[i] + lixeiraLargura &&
                                    x + TAM / 2 > lixeiraX[i] &&
                                    y - TAM / 2 < lixeiraY + lixeiraAltura &&
                                    y + TAM / 2 > lixeiraY) {

                                    vidas--;
                                    break;
                                }
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1
                            }
                        }
                    }

<<<<<<< HEAD

                    /* SOLTAR LIXO COM C */

                    if (soltarLixo) {

                        if (lixoCarregado != -1) {

                            int indice = lixoCarregado;

                            /* O lixo volta para o inicio da tela.
                               Nao perde pontos nem vidas. */

                            sortearLixo(
                                &lixos[indice],
                                -lixoAltura
                            );

                            lixoCarregado = -1;
                        }

                        soltarLixo = false;
                    }


                    /* DEPOSITAR LIXO */

                    if (colocarLixo && lixoCarregado != -1) {

                        int indice = lixoCarregado;

                        bool encontrouLixeira = false;

                        /* Descobre se o personagem esta em uma lixeira */

                        for (int i = 0; i < 4; i++) {

                            if (x + TAM / 2 > lixeiraX[i] &&
                                x - TAM / 2 < lixeiraX[i] + lixeiraLargura &&
                                y + TAM / 2 > lixeiraY &&
                                y - TAM / 2 < lixeiraY + lixeiraAltura) {

                                encontrouLixeira = true;

                                /* Descobre a lixeira correta */

                                int lixeiraCorreta =
                                    indiceLixeiraDoTipo(lixos[indice].tipo);


                                /* VERIFICA SE O DEPOSITO ESTA CORRETO */

                                if (lixos[indice].tipo == tipoLixoCorreto &&
                                    i == lixeiraCorreta) {

                                    /* DEPOSITO CORRETO */

                                    pontuacao++;
                                    acertosNaFase++;


                                    /* VERIFICA SE AVANCOU DE FASE */

                                    if (acertosNaFase >= ACERTOS_PARA_PROXIMA_FASE) {

                                        if (fase < 4) {

                                            fase++;

                                            acertosNaFase = 0;

                                            tipoLixoCorreto =
                                                tipoCorretoDaFase(fase);

                                            cenarioAtual = tipoLixoCorreto;
                                        }
                                    }
                                }

                                else {

                                    /* DEPOSITO ERRADO */

                                    if (tempoProtecao == 0) {

                                        vidas--;

                                        tempoProtecao = 60;
                                    }
                                }

                                break;
                            }
                        }


                        /* Remove o lixo depositado */

                        if (encontrouLixeira) {

                            sortearLixo(
                                &lixos[indice],
                                -lixoAltura
                            );

                            lixoCarregado = -1;
                        }
=======
                    colocarLixo = false;

                    /* Pegar lixo (por enquanto nao ganha ponto) */

                    if (!carregando &&
                        x - TAM / 2 < lixoX + lixoLargura &&
                        x + TAM / 2 > lixoX &&
                        y - TAM / 2 < lixoY + lixoAltura &&
                        y + TAM / 2 > lixoY) {

                        carregando = true;
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1
                    }

                    colocarLixo = false;


                    /* COLISAO COM OS LIXOS QUE ESTAO CAINDO */

                    /* So causa dano se o personagem estiver
                       segurando o lixo correto da fase. */

                    if (lixoCarregado != -1 &&
                        lixos[lixoCarregado].tipo == tipoLixoCorreto &&
                        tempoProtecao == 0) {

                        for (int i = 0; i < MAX_LIXOS; i++) {

                            /* Ignora o lixo que esta sendo carregado */

                            if (i == lixoCarregado)
                                continue;

                            /* Verifica colisao entre personagem e lixo */

                            if (x - TAM / 2 < lixos[i].x + lixoLargura &&
                                x + TAM / 2 > lixos[i].x &&
                                y - TAM / 2 < lixos[i].y + lixoAltura &&
                                y + TAM / 2 > lixos[i].y) {

                                vidas--;

                                tempoProtecao = 60;

                                break;
                            }
                        }
                    }


                    /* MOVIMENTO DO INIMIGO */

                    inimigoX += velocidadeInimigo * direcaoInimigo;

                    if (inimigoX <= 0) {

                        inimigoX = 0;
                        direcaoInimigo = 1;
                    }

                    if (inimigoX + inimigoTAM >= LARGURA) {

                        inimigoX = LARGURA - inimigoTAM;
                        direcaoInimigo = -1;
                    }


                    /* PROTECAO */

                    if (tempoProtecao > 0) {

                        tempoProtecao--;
                    }


                    /* COLISAO COM O INIMIGO */

                    if (tempoProtecao == 0 &&
                        x + TAM / 2 > inimigoX &&
                        x - TAM / 2 < inimigoX + inimigoTAM &&
                        y + TAM / 2 > inimigoY &&
                        y - TAM / 2 < inimigoY + inimigoTAM) {

                        vidas--;

                        tempoProtecao = 60;
                    }


                    /* GAME OVER */

                    if (vidas <= 0) {

                        vidas = 0;

                        estadoJogo = GAME_OVER;
                    }
                }
            }

            redesenhar = true;

            break;
        }
        }

<<<<<<< HEAD

        /* 11. DESENHO DAS TELAS */
=======
        /* 9. DESENHO DAS TELAS */
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1

        if (redesenhar && al_is_event_queue_empty(fila)) {

            redesenhar = false;

            al_clear_to_color(al_map_rgb(220, 235, 245));


            /* TELA DO MENU */

            if (estadoJogo == MENU) {

                desenharMenu(fonte, opcaoMenu);
            }


            /* TELA DE CONFIGURACOES */

            else if (estadoJogo == CONFIGURACOES) {

                desenharConfiguracoes(fonte);
            }


            /* TELA DO JOGO */

            else if (estadoJogo == JOGANDO ||
                estadoJogo == GAME_OVER) {


<<<<<<< HEAD
                /* CENARIO */

                cenarios(cenarioAtual);


                /* LIXEIRAS */

                for (int i = 0; i < 4; i++) {
=======
                cenarios(cenarioAtual);


                /* Teste das lixeiras */

                for (int i = 0; i < 4; i++) {

                    al_draw_rectangle(
                        lixeiraX[i], lixeiraY,
                        lixeiraX[i] + lixeiraLargura,
                        lixeiraY + lixeiraAltura,
                        al_map_rgb(255, 0, 255),
                        2
                    );
                }

                /* Lixo (se estiver carregando, fica em cima do personagem) */

                if (carregando) {

                    al_draw_filled_rectangle(
                        x - lixoLargura / 2,
                        y - TAM / 2 - lixoAltura,
                        x + lixoLargura / 2,
                        y - TAM / 2,
                        al_map_rgb(150, 75, 0)
                    );
                }

                else {

                    al_draw_filled_rectangle(
                        lixoX, lixoY,
                        lixoX + lixoLargura,
                        lixoY + lixoAltura,
                        al_map_rgb(150, 75, 0)
                    );
                }

>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1

                    al_draw_rectangle(
                        lixeiraX[i],
                        lixeiraY,
                        lixeiraX[i] + lixeiraLargura,
                        lixeiraY + lixeiraAltura,
                        al_map_rgb(255, 0, 255),
                        2
                    );
                }


                /* LIXOS */

                for (int i = 0; i < MAX_LIXOS; i++) {

                    if (i == lixoCarregado) {

                        desenharLixo(
                            lixos[i].tipo,
                            x - lixoLargura / 2,
                            y - TAM / 2 - lixoAltura
                        );
                    }

                    else {

                        desenharLixo(
                            lixos[i].tipo,
                            lixos[i].x,
                            lixos[i].y
                        );
                    }
                }


                /* INIMIGO */

                desenharInimigo(inimigoX, inimigoY);


                /* PERSONAGEM */

                bool piscando = (tempoProtecao > 0 &&
                    (tempoProtecao / 5) % 2 == 0);

                desenharEco(x, y, olhandoEsquerda, piscando);


                /* TEXTOS DA TELA */

                char texto[100];


                /* MOVIMENTACAO */

                al_draw_text(
                    fonte,
                    al_map_rgb(30, 30, 30),
                    10, 10, 0,
<<<<<<< HEAD
                    "Setas: andar e pular | ESPACO: depositar | ESC: menu"
=======
                    "Setas: andar & pular | ESPACO: soltar lixo | ESC: menu"
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1
                );


                /* PONTUACAO */

                snprintf(
                    texto,
                    sizeof(texto),
                    "Pontuacao: %d",
                    pontuacao
                );

                al_draw_text(
                    fonte,
                    al_map_rgb(0, 0, 0),
                    10, 35, 0,
                    texto
                );


                /* FASE */

                snprintf(
                    texto,
                    sizeof(texto),
                    "Fase: %d",
                    fase
                );

                al_draw_text(
                    fonte,
                    al_map_rgb(0, 0, 0),
                    10, 60, 0,
                    texto
                );


                /* LIXO QUE PRECISA SER DEPOSITADO */

                snprintf(
                    texto,
                    sizeof(texto),
                    "Lixo correto: %s",
                    nomeLixoDaFase(fase)
                );

                al_draw_text(
                    fonte,
                    al_map_rgb(0, 100, 0),
                    10, 85, 0,
                    texto
                );


                /* PROGRESSO DA FASE */

                snprintf(
                    texto,
                    sizeof(texto),
                    "Depositos corretos: %d/%d",
                    acertosNaFase,
                    ACERTOS_PARA_PROXIMA_FASE
                );

                al_draw_text(
                    fonte,
                    al_map_rgb(0, 0, 0),
                    10, 110, 0,
                    texto
                );


                /* BOTAO VISUAL PARA SOLTAR LIXO */

                if (lixoCarregado != -1) {

                    al_draw_filled_rectangle(
                        610, 65,
                        780, 105,
                        al_map_rgb(40, 120, 60)
                    );

                    al_draw_rectangle(
                        610, 65,
                        780, 105,
                        al_map_rgb(0, 0, 0),
                        2
                    );

                    al_draw_text(
                        fonte,
                        al_map_rgb(255, 255, 255),
                        695, 79,
                        ALLEGRO_ALIGN_CENTER,
                        "C - SOLTAR LIXO"
                    );
                }


                /* CORACOES */

                for (int i = 0; i < vidas; i++) {

                    float coracaoX = 680 + i * 35;
                    float coracaoY = 20;

                    al_draw_filled_circle(
                        coracaoX + 7,
                        coracaoY + 7,
                        7,
                        al_map_rgb(230, 0, 0)
                    );

                    al_draw_filled_circle(
                        coracaoX + 17,
                        coracaoY + 7,
                        7,
                        al_map_rgb(230, 0, 0)
                    );

                    al_draw_filled_triangle(
                        coracaoX,
                        coracaoY + 9,
                        coracaoX + 24,
                        coracaoY + 9,
                        coracaoX + 12,
                        coracaoY + 25,
                        al_map_rgb(230, 0, 0)
                    );
                }


                /* GAME OVER */

                if (estadoJogo == GAME_OVER) {

                    al_draw_filled_rectangle(
                        200, 220,
                        600, 370,
                        al_map_rgb(30, 30, 30)
                    );

                    al_draw_text(
                        fonte,
                        al_map_rgb(255, 50, 50),
                        400, 250,
                        ALLEGRO_ALIGN_CENTER,
                        "GAME OVER"
                    );

                    al_draw_text(
                        fonte,
                        al_map_rgb(255, 255, 255),
                        400, 280,
                        ALLEGRO_ALIGN_CENTER,
                        "Voce perdeu todas as vidas!"
                    );

                    al_draw_text(
                        fonte,
                        al_map_rgb(255, 255, 0),
                        400, 320,
                        ALLEGRO_ALIGN_CENTER,
                        "Pressione R para jogar novamente"
                    );

                    al_draw_text(
                        fonte,
                        al_map_rgb(255, 255, 255),
                        400, 345,
                        ALLEGRO_ALIGN_CENTER,
                        "ESC para voltar ao menu"
                    );
                }
            }

            al_flip_display();
        }
    }

<<<<<<< HEAD

    /* 12. LIBERACAO DOS RECURSOS */

    spritesLiberar();

    cenariosLiberar();
=======
    /* 10. Liberacao dos recursos */
>>>>>>> 61d9c770c9b33d6918c59610c563ab553d9380f1

    cenariosLiberar();
    al_destroy_font(fonte);

    al_destroy_event_queue(fila);

    al_destroy_timer(timer);

    al_destroy_display(janela);

    return 0;
}