package com.hotelvespera.game;

import org.libsdl.app.SDLActivity;

/**
 * Atividade principal do HOTEL VÉSPERA (C++17 + SDL2).
 *
 * Toda a lógica do jogo vive nas bibliotecas nativas:
 *   - libSDL2.so  (SDL 2.32.10 compilada a partir de third_party/SDL2)
 *   - libmain.so  (o jogo; exporta SDL_main)
 *
 * O SDLActivity carrega as bibliotecas na ordem retornada por getLibraries()
 * e chama a função retornada por getMainFunction() numa thread própria.
 */
public class HotelActivity extends SDLActivity {

    @Override
    protected String[] getLibraries() {
        return new String[] { "SDL2", "main" };
    }

    @Override
    protected String getMainFunction() {
        return "SDL_main";
    }
}
