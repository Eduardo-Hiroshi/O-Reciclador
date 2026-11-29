#include "sprites.h"

#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>

/* Tamanho (em pixels) com que cada sprite aparece na tela.
   Mude aqui se quiser deixar maior ou menor. */
#define TAM_ECO     100
#define TAM_INIMIGO 80
#define TAM_LIXO    80

static void desenharEscalado(ALLEGRO_BITMAP* img, float x, float y, float larg, float alt, int flags)
{
    al_draw_scaled_bitmap(
        img,
        0, 0,
        al_get_bitmap_width(img),
        al_get_bitmap_height(img),
        x, y,
        larg, alt,
        flags
    );
}

static ALLEGRO_BITMAP* carregarSprite(const char* caminho)
{
    ALLEGRO_BITMAP* b = al_load_bitmap(caminho);
    if (!b)
        fprintf(stderr, "Nao foi possivel carregar: %s\n", caminho);
    return b;
}

static ALLEGRO_BITMAP* sprEco = NULL;
static ALLEGRO_BITMAP* sprEcoCarregando = NULL;
static ALLEGRO_BITMAP* sprInimigo = NULL;
static ALLEGRO_BITMAP* sprLixo[TOTAL_CENARIOS] = { NULL };
static bool ecoCarregando = false;

bool spritesCarregar(void)
{
    /* O addon de imagem ja foi iniciado em cenariosCarregar() */

    sprEco = carregarSprite("imagens/eco.png");
    sprEcoCarregando = carregarSprite("imagens/eco_carregando.png");
    sprInimigo = carregarSprite("imagens/inimigo.png");
    sprLixo[CENARIO_PAPEL] = carregarSprite("imagens/papel_lixo.png");
    sprLixo[CENARIO_PLASTICO] = carregarSprite("imagens/plastico_lixo.png");
    sprLixo[CENARIO_VIDRO] = carregarSprite("imagens/vidro_lixo.png");
    sprLixo[CENARIO_METAL] = carregarSprite("imagens/metal_lixo.png");

    bool ok = sprEco && sprEcoCarregando && sprInimigo;
    for (int i = 0; i < TOTAL_CENARIOS; i++)
        if (!sprLixo[i]) ok = false;

    if (!ok) {
        fprintf(stderr, "Falha ao carregar os sprites da pasta imagens.\n");
        spritesLiberar();
        return false;
    }
    return true;
}


void ecoDefinirCarregando(bool carregando)
{
    ecoCarregando = carregando;
}

void desenharEco(float x, float y, bool olhandoEsquerda, bool piscando)
{
    ALLEGRO_BITMAP* spriteAtual = ecoCarregando ? sprEcoCarregando : sprEco;
    if (!spriteAtual || piscando) return;
    desenharEscalado(spriteAtual, x - TAM_ECO / 2.0f, y - TAM_ECO / 2.0f,
        TAM_ECO, TAM_ECO,
        olhandoEsquerda ? ALLEGRO_FLIP_HORIZONTAL : 0);
}

void desenharInimigo(float x, float y)
{
    if (sprInimigo) desenharEscalado(sprInimigo, x, y, TAM_INIMIGO, TAM_INIMIGO, 40);
}

void desenharLixo(int tipo, float x, float y)
{
    if (tipo < 0 || tipo >= TOTAL_CENARIOS || !sprLixo[tipo]) return;
    desenharEscalado(sprLixo[tipo], x, y, TAM_LIXO, TAM_LIXO, 40);
}

void spritesLiberar(void)
{
    al_destroy_bitmap(sprEco);
    al_destroy_bitmap(sprEcoCarregando);
    al_destroy_bitmap(sprInimigo);
    for (int i = 0; i < TOTAL_CENARIOS; i++)
        al_destroy_bitmap(sprLixo[i]);
    sprEco = sprEcoCarregando = sprInimigo = NULL;
    for (int i = 0; i < TOTAL_CENARIOS; i++) sprLixo[i] = NULL;
}