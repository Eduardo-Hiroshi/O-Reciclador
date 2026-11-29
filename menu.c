#include <stdio.h>
#include "menu.h"

#define LARGURA 1024
#define ALTURA 768

void desenharMenu(ALLEGRO_FONT* fonte, int opcaoMenu)
{
    al_draw_text(
        fonte,
        al_map_rgb(30, 120, 50),
        LARGURA / 2, ALTURA * 0.2,
        ALLEGRO_ALIGN_CENTER,
        "O RECICLADOR"
    );

    al_draw_text(
        fonte,
        al_map_rgb(0, 0, 0),
        LARGURA / 2, ALTURA * 0.25,
        ALLEGRO_ALIGN_CENTER,
        "Ajude a salvar o planeta!"
    );

    const char* opcoes[] = {
        "Jogar",
        "Configurações",
        "Sair"
    };

    for (int i = 0; i < 3; i++)
    {
        ALLEGRO_COLOR cor;

        if (i == opcaoMenu)
            cor = al_map_rgb(30, 160, 50);
        else
            cor = al_map_rgb(0, 0, 0);

        char texto[100];

        if (i == opcaoMenu)
            snprintf(texto, sizeof(texto), "> %s", opcoes[i]);
        else
            snprintf(texto, sizeof(texto), "  %s", opcoes[i]);

        al_draw_text(
            fonte,
            cor,
            LARGURA / 2, ALTURA * 0.36 + (i * 60),
            ALLEGRO_ALIGN_CENTER,
            texto
        );
    }
}

void desenharConfiguracoes(ALLEGRO_FONT* fonte)
{
    al_draw_text(
        fonte,
        al_map_rgb(30, 120, 50),
        LARGURA / 2, ALTURA * 0.2,
        ALLEGRO_ALIGN_CENTER,
        "CONFIGURAÇÕES"
    );

    al_draw_text(
        fonte,
        al_map_rgb(0, 0, 0),
        LARGURA / 2, ALTURA * 0.27,
        ALLEGRO_ALIGN_CENTER,
        "Controles:"
    );

    al_draw_text(
        fonte,
        al_map_rgb(0, 0, 0),
        LARGURA / 2, ALTURA * 0.26 + 60,
        ALLEGRO_ALIGN_CENTER,
        "Setas: movimentar"
    );

    al_draw_text(
        fonte,
        al_map_rgb(0, 0, 0),
        LARGURA / 2, ALTURA * 0.26 + 120,
        ALLEGRO_ALIGN_CENTER,
        "Cima: pular"
    );

    al_draw_text(
        fonte,
        al_map_rgb(0, 0, 0),
        LARGURA / 2, ALTURA * 0.26 + 180,
        ALLEGRO_ALIGN_CENTER,
        "Espaço: depositar"
    );

    al_draw_text(
        fonte,
        al_map_rgb(0, 0, 0),
        LARGURA / 2, ALTURA * 0.26 + 240,
        ALLEGRO_ALIGN_CENTER,
        "C: soltar o lixo"
    );

    al_draw_text(
        fonte,
        al_map_rgb(0, 0, 0),
        LARGURA / 2, ALTURA * 0.26 + 300,
        ALLEGRO_ALIGN_CENTER,
        "Pressione ESC para voltar"
    );
}