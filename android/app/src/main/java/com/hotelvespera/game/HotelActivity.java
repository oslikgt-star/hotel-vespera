package com.hotelvespera.game;

import android.view.Window;
import android.view.WindowManager;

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
 *
 * A opção "Manter tela acesa no plantão" é aplicada pelo lado nativo via JNI,
 * chamando setVesperaKeepScreenOn(boolean) nesta atividade.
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

    /** Chamada via JNI por Game::applyKeepAwake() na thread da SDL. */
    public void setVesperaKeepScreenOn(final boolean enabled) {
        runOnUiThread(new Runnable() {
            @Override
            public void run() {
                try {
                    Window window = getWindow();
                    if (window == null) return;
                    if (enabled) {
                        window.addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
                    } else {
                        window.clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
                    }
                } catch (RuntimeException ignored) {
                    // A atividade pode estar sendo destruída; não derrubar o jogo.
                }
            }
        });
    }
}
