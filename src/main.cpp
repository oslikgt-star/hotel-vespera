#include "hotel/Game.hpp"

#include <string>
#include <vector>

// On Android SDL_main.h maps main() to SDL_main(), which SDLActivity invokes
// from libmain.so. On desktop this is an ordinary main().
int main(int argc, char* argv[]) {
  std::vector<std::string> args;
  for (int i = 1; i < argc; i++) {
    if (argv[i]) args.emplace_back(argv[i]);
  }
  hotel::Game game;
  return game.run(args);
}
