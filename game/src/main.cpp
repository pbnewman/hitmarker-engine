#include "game_app.h"

int main() {
    game::GameApp app;

    if (!app.init()) {
        return 1;
    }

    app.run();
    app.shutdown();

    return 0;
}
