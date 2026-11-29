#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>

#include "menu.h"
#include "cenarios.h"
#include "sprites.h"

#define LARGURA 1024
#define ALTURA 768
#define FPS 60.0

#define MAX_LIXOS 6
#define ACERTOS_PARA_PROXIMA_FASE 10
#define MAX_INIMIGOS 2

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

/* Desenha um texto branco com contorno preto.
   Primeiro desenha o texto preto 2 pixels para cada lado,
   depois desenha o texto branco por cima. */

static void desenharTextoContorno(ALLEGRO_FONT* fonte, float x, float y, int alinhamento, const char* texto)
{
    for (int dx = -2; dx <= 2; dx += 2) {

        for (int dy = -2; dy <= 2; dy += 2) {

            if (dx != 0 || dy != 0) {
                al_draw_text(
                    fonte,
                    al_map_rgb(0, 0, 0),
                    x + dx, y + dy,
                    alinhamento,
                    texto
                );
            }
        }
    }

    al_draw_text(
        fonte,
        al_map_rgb(255, 255, 255),
        x, y,
        alinhamento,
        texto
    );
}

/* Desenha um coracao com o canto de cima a esquerda em (x, y) */

static void desenharCoracao(float x, float y, ALLEGRO_COLOR cor)
{
    al_draw_filled_circle(x + 7, y + 7, 7, cor);
    al_draw_filled_circle(x + 17, y + 7, 7, cor);
    al_draw_filled_triangle(x, y + 9, x + 24, y + 9, x + 12, y + 25, cor);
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
        !al_init_font_addon() ||
        !al_init_ttf_addon()) {

        fprintf(stderr, "Falha ao iniciar modulos.\n");
        return 1;
    }

    /* 2. Criacao dos recursos */

    ALLEGRO_DISPLAY* janela = al_create_display(LARGURA, ALTURA);
    ALLEGRO_TIMER* timer = al_create_timer(1.0 / FPS);
    ALLEGRO_EVENT_QUEUE* fila = al_create_event_queue();
    ALLEGRO_FONT* fonte = al_load_ttf_font("fontes/PressStart2P-Regular.ttf", 16, 0);

    if (!janela || !timer || !fila || !fonte) {
        fprintf(stderr, "Falha ao criar recursos.\n");
        return 1;
    }

    if (!cenariosCarregar()) {
        return 1;
    }

    if (!spritesCarregar()) {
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
    int fase = 1;
    int cenarioAtual = CENARIO_PAPEL;

    bool teclas[ALLEGRO_KEY_MAX] = { false };

    bool rodando = true;
    bool redesenhar = true;
    bool pulou = false;
    bool colocarLixo = false;
    bool soltarLixo = false;
    bool reiniciar = false;

    /* 4. Personagem */

    const float TAM = 50.0f;
    const float VEL = 4.0f;

    float pisoY = ALTURA * 0.93;

    float x = LARGURA / 2.0f;
    float y = pisoY - TAM / 2;

    float velocidadeY = 0;
    float gravidade = 0.5f;
    float forcaPulo = -11.0f;

    bool noChao = true;
    bool olhandoEsquerda = false;

    /* 5. Lixos */

    float lixoLargura = 80; /*onde o lixo fica em cima da cabeça X */
    float lixoAltura = 100; /*onde o lixo fica em cima da cabeça Y */

    Lixo lixos[MAX_LIXOS];

    for (int i = 0; i < MAX_LIXOS; i++) {
        sortearLixo(
            &lixos[i],
            -lixoAltura - i * 120.0f
        );
    }

    int lixoCarregado = -1;

    /* 6. Lixeiras */

    float lixeiraX[4] = { 40, 165, 755, 875 };
    float lixeiraY = ALTURA * 0.75;
    float lixeiraLargura = 100;
    float lixeiraAltura = 140;

    /* 7. Pontuacao e progresso */

    int pontuacao = 0;
    int acertosNaFase = 0;
    int tipoLixoCorreto = tipoCorretoDaFase(fase);

    /* 8. Vidas */

    int vidas = 3;
    int tempoProtecao = 0;

    /* 9. Inimigo */

    float inimigoY = pisoY - 40;
    float inimigoTAM = 40;

    /* 1 inimigo no comeco; o 2o aparece no 3o cenario (vidro) */

    float inimigoX[MAX_INIMIGOS] = { 100, 0 };
    int direcaoInimigo[MAX_INIMIGOS] = { 1, -1 };
    int totalInimigos = 1;

    float velocidadeInimigo = 2;

    /* 10. Loop principal */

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
                    pulou = false;
                    colocarLixo = false;
                    soltarLixo = false;
                }

                /* Pular */

                if (ev.keyboard.keycode == ALLEGRO_KEY_UP) {
                    pulou = true;
                }

                /* Depositar lixo */

                if (ev.keyboard.keycode == ALLEGRO_KEY_SPACE) {
                    colocarLixo = true;
                }

                /* Soltar lixo com a tecla C */

                if (ev.keyboard.keycode == ALLEGRO_KEY_C) {
                    soltarLixo = true;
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

                    pulou = false;
                    colocarLixo = false;
                    soltarLixo = false;

                    lixoCarregado = -1;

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

                    totalInimigos = 1;
                    inimigoX[0] = 100;
                    direcaoInimigo[0] = 1;

                    for (int i = 0; i < ALLEGRO_KEY_MAX; i++) {
                        teclas[i] = false;
                    }

                    estadoJogo = JOGANDO;
                    reiniciar = false;
                }

                if (estadoJogo == JOGANDO) {

                    /* MOVIMENTO HORIZONTAL */

                    if (teclas[ALLEGRO_KEY_LEFT]) {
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

                    /* PULO */

                    if (pulou && noChao) {
                        velocidadeY = forcaPulo;
                        noChao = false;
                    }

                    pulou = false;

                    /* GRAVIDADE */

                    y += velocidadeY;
                    velocidadeY += gravidade;

                    noChao = false;

                    /* POUSAR NO CHAO */

                    if (y + TAM / 2 >= pisoY) {
                        y = pisoY - TAM / 2;
                        velocidadeY = 0;
                        noChao = true;
                    }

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
                            }
                        }
                    }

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

                                int lixeiraCorreta = indiceLixeiraDoTipo(lixos[indice].tipo);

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
                                            tipoLixoCorreto = tipoCorretoDaFase(fase);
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

                    /* QUANTIDADE DE INIMIGOS (2 a partir do cenario de vidro) */

                    int inimigosDoCenario = 1;

                    if (cenarioAtual >= CENARIO_VIDRO)
                        inimigosDoCenario = 2;

                    /* Se o cenario pede mais um inimigo, ele aparece na ponta direita da tela */

                    if (totalInimigos < inimigosDoCenario) {
                        inimigoX[1] = LARGURA - inimigoTAM;
                        direcaoInimigo[1] = -1;
                        totalInimigos = 2;
                    }

                    /* Se o cenario pede menos inimigos, o segundo sai */

                    if (totalInimigos > inimigosDoCenario)
                        totalInimigos = inimigosDoCenario;

                    /* VELOCIDADE DOS INIMIGOS (aumenta 0.15 a cada ponto, maximo 6) */

                    velocidadeInimigo = 2 + pontuacao * 0.15f;

                    if (velocidadeInimigo > 6)
                        velocidadeInimigo = 6;

                    /* MOVIMENTO DOS INIMIGOS */

                    for (int i = 0; i < totalInimigos; i++) {

                        inimigoX[i] += velocidadeInimigo * direcaoInimigo[i];

                        if (inimigoX[i] <= 0) {
                            inimigoX[i] = 0;
                            direcaoInimigo[i] = 1;
                        }

                        if (inimigoX[i] + inimigoTAM >= LARGURA) {
                            inimigoX[i] = LARGURA - inimigoTAM;
                            direcaoInimigo[i] = -1;
                        }
                    }

                    /* PROTECAO */

                    if (tempoProtecao > 0) {
                        tempoProtecao--;
                    }

                    /* COLISAO COM OS INIMIGOS */

                    for (int i = 0; i < totalInimigos; i++) {

                        if (tempoProtecao == 0 &&
                            x + TAM / 2 > inimigoX[i] &&
                            x - TAM / 2 < inimigoX[i] + inimigoTAM &&
                            y + TAM / 2 > inimigoY &&
                            y - TAM / 2 < inimigoY + inimigoTAM) {

                            vidas--;
                            tempoProtecao = 60;
                        }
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

        /* 11. DESENHO DAS TELAS */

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

                /* CENARIO */

                cenarios(cenarioAtual);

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

                /* INIMIGOS */

                for (int i = 0; i < totalInimigos; i++) {
                    desenharInimigo(inimigoX[i], inimigoY);
                }

                /* PERSONAGEM */

                bool piscando = (tempoProtecao > 0 &&
                    (tempoProtecao / 5) % 2 == 0);

                ecoDefinirCarregando(lixoCarregado != -1);
                desenharEco(x, y, olhandoEsquerda, piscando);

                /* TEXTOS DA TELA */

                char texto[100];

                /* CONTROLES (um embaixo do outro) */

                desenharTextoContorno(fonte, 10, 10, 0, "Setas: andar e pular");
                desenharTextoContorno(fonte, 10, 38, 0, "ESPAÇO: depositar");
                desenharTextoContorno(fonte, 10, 66, 0, "C: soltar o lixo");
                desenharTextoContorno(fonte, 10, 94, 0, "ESC: menu");

                /* PONTUACAO (centralizada no topo) */

                snprintf(
                    texto,
                    sizeof(texto),
                    "Pontuação: %d",
                    pontuacao
                );

                desenharTextoContorno(fonte, LARGURA / 2, 10, ALLEGRO_ALIGN_CENTER, texto);

                /* CORACOES (com contorno preto) */

                for (int i = 0; i < vidas; i++) {

                    float coracaoX = LARGURA * 0.9 + i * 35;
                    float coracaoY = 20;

                    /* Contorno: o coracao preto, 2 pixels para cada lado */

                    for (int dx = -2; dx <= 2; dx += 2) {

                        for (int dy = -2; dy <= 2; dy += 2) {

                            if (dx != 0 || dy != 0) {
                                desenharCoracao(
                                    coracaoX + dx,
                                    coracaoY + dy,
                                    al_map_rgb(0, 0, 0)
                                );
                            }
                        }
                    }

                    /* Coracao vermelho por cima */

                    desenharCoracao(coracaoX, coracaoY, al_map_rgb(230, 0, 0));
                }

                /* GAME OVER */

                if (estadoJogo == GAME_OVER) {

                    al_draw_filled_rectangle(
                        LARGURA / 2 - 300, ALTURA / 2 - 105,
                        LARGURA / 2 + 300, ALTURA / 2 + 105,
                        al_map_rgb(30, 30, 30)
                    );

                    al_draw_text(
                        fonte,
                        al_map_rgb(255, 50, 50),
                        LARGURA / 2, ALTURA / 2 - 77,
                        ALLEGRO_ALIGN_CENTER,
                        "GAME OVER"
                    );

                    al_draw_text(
                        fonte,
                        al_map_rgb(255, 255, 255),
                        LARGURA / 2, ALTURA / 2 - 35,
                        ALLEGRO_ALIGN_CENTER,
                        "Você perdeu todas as vidas!"
                    );

                    al_draw_text(
                        fonte,
                        al_map_rgb(255, 255, 0),
                        LARGURA / 2, ALTURA / 2 + 17,
                        ALLEGRO_ALIGN_CENTER,
                        "Pressione R para jogar novamente"
                    );

                    al_draw_text(
                        fonte,
                        al_map_rgb(255, 255, 255),
                        LARGURA / 2, ALTURA / 2 + 59,
                        ALLEGRO_ALIGN_CENTER,
                        "ESC para voltar ao menu"
                    );
                }
            }

            al_flip_display();
        }
    }

    /* 12. LIBERACAO DOS RECURSOS */

    spritesLiberar();
    cenariosLiberar();
    al_destroy_font(fonte);
    al_destroy_event_queue(fila);
    al_destroy_timer(timer);
    al_destroy_display(janela);

    return 0;
}