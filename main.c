
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

#include "menu.h"
#include "cenarios.h"

#define LARGURA 800
#define ALTURA 600
#define FPS 60.0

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

    al_set_window_title(janela, "O Reciclador");

    al_register_event_source(fila, al_get_display_event_source(janela));
    al_register_event_source(fila, al_get_timer_event_source(timer));
    al_register_event_source(fila, al_get_keyboard_event_source());

    srand((unsigned int)time(NULL));

    /* 3. Estados do jogo */

    int estadoJogo = MENU;
    int opcaoMenu = 0;
    int cenarioAtual = CENARIO_PAPEL;

    bool teclas[ALLEGRO_KEY_MAX] = { false };
    bool rodando = true;
    bool redesenhar = true;
    bool pulou = false;
    bool colocarLixo = false;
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

    /* 5. Lixo caindo */

    float lixoX = 400;
    float lixoY = -40;

    float lixoLargura = 40;
    float lixoAltura = 40;
    float velocidadeLixo = 3;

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

    /* 6. Vidas */

    int vidas = 3;
    int tempoProtecao = 0;

    /* 7. Inimigo */

    float inimigoX = 100;
    float inimigoY = pisoY - 40;
    float inimigoTAM = 40;

    float velocidadeInimigo = 2;
    int direcaoInimigo = 1;

    /* 8. Loop principal */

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
                        estadoJogo = JOGANDO;
                    }

                    else if (opcaoMenu == 1) {
                        estadoJogo = CONFIGURACOES;
                    }

                    else if (opcaoMenu == 2) {
                        rodando = false;
                    }
                }

                if (ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
                    rodando = false;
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
                    pulou = false;
                    colocarLixo = false;
                }

                /* Seta para cima: pular */

                if (ev.keyboard.keycode == ALLEGRO_KEY_UP) {

                    pulou = true;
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

                if (ev.keyboard.keycode == ALLEGRO_KEY_R)
                    reiniciar = true;

                if (ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
                    estadoJogo = MENU;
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

                /* Reiniciar partida */

                if (reiniciar) {

                    x = LARGURA / 2.0f;
                    y = pisoY - TAM / 2;

                    velocidadeY = 0;
                    noChao = true;
                    pulou = false;
                    colocarLixo = false;
                    carregando = false;

                    vidas = 3;
                    pontuacao = 0;

                    tempoProtecao = 0;

                    lixoX = 400;
                    lixoY = -40;

                    inimigoX = 100;
                    direcaoInimigo = 1;

                    for (int i = 0; i < ALLEGRO_KEY_MAX; i++)
                        teclas[i] = false;

                    estadoJogo = JOGANDO;
                    reiniciar = false;
                }

                if (estadoJogo == JOGANDO) {

                    /* Movimento horizontal */

                    if (teclas[ALLEGRO_KEY_LEFT])
                        x -= VEL;

                    if (teclas[ALLEGRO_KEY_RIGHT])
                        x += VEL;

                    /* Limites da tela */

                    if (x < TAM / 2)
                        x = TAM / 2;

                    if (x > LARGURA - TAM / 2)
                        x = LARGURA - TAM / 2;

                    /* Pulo */

                    if (pulou && noChao) {
                        velocidadeY = forcaPulo;
                        noChao = false;
                    }

                    pulou = false;



                    /* Gravidade */

                    y += velocidadeY;
                    velocidadeY += gravidade;

                    noChao = false;

                    /* Pousar no chao */

                    if (y + TAM / 2 >= pisoY) {

                        y = pisoY - TAM / 2;
                        velocidadeY = 0;
                        noChao = true;
                    }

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
                            }
                        }
                    }

                    colocarLixo = false;

                    /* Pegar lixo (por enquanto nao ganha ponto) */

                    if (!carregando &&
                        x - TAM / 2 < lixoX + lixoLargura &&
                        x + TAM / 2 > lixoX &&
                        y - TAM / 2 < lixoY + lixoAltura &&
                        y + TAM / 2 > lixoY) {

                        carregando = true;
                    }

                    /* Movimento do inimigo */

                    inimigoX += velocidadeInimigo * direcaoInimigo;

                    if (inimigoX <= 0) {

                        inimigoX = 0;
                        direcaoInimigo = 1;
                    }

                    if (inimigoX + inimigoTAM >= LARGURA) {

                        inimigoX = LARGURA - inimigoTAM;
                        direcaoInimigo = -1;
                    }

                    /* Colisao com o inimigo */

                    if (tempoProtecao > 0)
                        tempoProtecao--;

                    if (tempoProtecao == 0 &&
                        x + TAM / 2 > inimigoX &&
                        x - TAM / 2 < inimigoX + inimigoTAM &&
                        y + TAM / 2 > inimigoY &&
                        y - TAM / 2 < inimigoY + inimigoTAM) {

                        vidas--;
                        tempoProtecao = 60;
                    }

                    /* Game Over */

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

        /* 9. DESENHO DAS TELAS */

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

                /* Piso */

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


                /* Inimigo */

                al_draw_filled_rectangle(
                    inimigoX, inimigoY,
                    inimigoX + inimigoTAM,
                    inimigoY + inimigoTAM,
                    al_map_rgb(200, 40, 40)
                );

                /* Personagem */

                ALLEGRO_COLOR corPersonagem =
                    al_map_rgb(155, 210, 190);

                if (tempoProtecao > 0 &&
                    (tempoProtecao / 5) % 2 == 0) {

                    corPersonagem = al_map_rgb(255, 255, 255);
                }

                al_draw_filled_rectangle(
                    x - TAM / 2,
                    y - TAM / 2,
                    x + TAM / 2,
                    y + TAM / 2,
                    corPersonagem
                );

                /* Texto de movimentacao */

                al_draw_text(
                    fonte,
                    al_map_rgb(30, 30, 30),
                    10, 10, 0,
                    "Setas: andar & pular | ESPACO: soltar lixo | ESC: menu"
                );

                /* Pontuacao */

                char texto[50];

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

                /* Tres coracoes */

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

    /* 10. Liberacao dos recursos */

    cenariosLiberar();
    al_destroy_font(fonte);
    al_destroy_event_queue(fila);
    al_destroy_timer(timer);
    al_destroy_display(janela);

    return 0;
}