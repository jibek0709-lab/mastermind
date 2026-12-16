#include <cstdlib>
#include <ctime>
#include <stack>
#include <emscripten/emscripten.h>
using namespace std;

// Структура
struct Attempt {
    int number;
    int digits[4];
    int exact;
    int wrong;
};

// Негизги класс
class Game {
protected:
    int a[4];
    int b[4];
    int exact;
    int wrong;

    stack<Attempt> history;

public:

    // Жашыруун кодду түзүү
    void generate() {
        for (int i = 0; i < 4; i++) {
            a[i] = rand() % 10;

            for (int j = 0; j < i; j++) {
                if (a[i] == a[j]) {
                    i--;
                    break;
                }
            }
        }
    }

    // Цифраларды текшерүү
    bool check() {
        for (int i = 0; i < 4; i++) {
            if (b[i] < 0 || b[i] > 9) {
                return false;
            }

            for (int j = 0; j < i; j++) {
                if (b[i] == b[j]) {
                    return false;
                }
            }
        }

        return true;
    }

    // Цифраларды салыштыруу
    void compare() {
        exact = 0;
        wrong = 0;

        for (int i = 0; i < 4; i++) {
            if (a[i] == b[i]) {
                exact++;
            }
        }

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                if (a[i] == b[j] && i != j) {
                    wrong++;
                }
            }
        }
    }

    // Рекурсивдик функция
    int hint(int i) {
        if (i == 4) {
            return -1;
        }

        if (a[i] != b[i]) {
            return i * 10 + a[i];
        }

        return hint(i + 1);
    }
};

// Туунду класс
class Mastermind : public Game {
private:
    int k;
    int hints;
    bool finished;

public:

    // Жаңы оюн
    void start() {
        generate();

        k = 0;
        hints = 1;
        exact = 0;
        wrong = 0;
        finished = false;

        while (!history.empty()) {
            history.pop();
        }
    }

    // Аракетти текшерүү
    int play(int d1, int d2, int d3, int d4) {

        if (finished) {
            return -2;
        }

        b[0] = d1;
        b[1] = d2;
        b[2] = d3;
        b[3] = d4;

        if (!check()) {
            return -1;
        }

        compare();

        k++;

        Attempt t;

        t.number = k;
        t.exact = exact;
        t.wrong = wrong;

        for (int i = 0; i < 4; i++) {
            t.digits[i] = b[i];
        }

        history.push(t);

        if (exact == 4) {
            finished = true;
            return 1;
        }

        if (k == 8) {
            finished = true;
            return 2;
        }

        return 0;
    }

    // Жардам алуу
    int getHint() {
        if (hints == 0 || k == 0 || finished) {
            return -1;
        }

        for (int i = 0; i < 4; i++) {
            b[i] = history.top().digits[i];
        }

        hints--;

        return hint(0);
    }

    int getExact() {
        return exact;
    }

    int getWrong() {
        return wrong;
    }

    int getAttempts() {
        return k;
    }

    int getHints() {
        return hints;
    }

    int getSecret(int i) {
        if (!finished || i < 0 || i > 3) {
            return -1;
        }

        return a[i];
    }

    // Аракеттердин тарыхы
    int getHistory(int row, int column) {
        stack<Attempt> temp = history;

        if (row < 0 || row >= k) {
            return -1;
        }

        for (int i = 0; i < row; i++) {
            temp.pop();
        }

        Attempt t = temp.top();

        if (column == 0) {
            return t.number;
        }

        if (column >= 1 && column <= 4) {
            return t.digits[column - 1];
        }

        if (column == 5) {
            return t.exact;
        }

        if (column == 6) {
            return t.wrong;
        }

        return -1;
    }
};

Mastermind g;

// Сайт менен байланыштыруу
extern "C" {

    EMSCRIPTEN_KEEPALIVE
    void startGame() {
        static bool seeded = false;

        if (!seeded) {
            srand(time(0));
            seeded = true;
        }

        g.start();
    }

    EMSCRIPTEN_KEEPALIVE
    int submitGuess(int a, int b, int c, int d) {
        return g.play(a, b, c, d);
    }

    EMSCRIPTEN_KEEPALIVE
    int getExact() {
        return g.getExact();
    }

    EMSCRIPTEN_KEEPALIVE
    int getWrong() {
        return g.getWrong();
    }

    EMSCRIPTEN_KEEPALIVE
    int getAttempts() {
        return g.getAttempts();
    }

    EMSCRIPTEN_KEEPALIVE
    int getHints() {
        return g.getHints();
    }

    EMSCRIPTEN_KEEPALIVE
    int getHint() {
        return g.getHint();
    }

    EMSCRIPTEN_KEEPALIVE
    int getSecret(int i) {
        return g.getSecret(i);
    }

    EMSCRIPTEN_KEEPALIVE
    int getHistory(int row, int column) {
        return g.getHistory(row, column);
    }
}
