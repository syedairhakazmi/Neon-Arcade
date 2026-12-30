// Neon Arcade: Higher or Lower, Rock Paper Scissors, Guess the Numbers (SFML 3)
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <optional>
#include <random>
#include <string>
#include <vector>
using namespace std;

const sf::Color INK(12, 10, 32), CARD(30, 26, 66), WHITE(245, 245, 255), DIM(160, 160, 200),
    CYAN(34, 211, 238), PINK(244, 114, 182), GOLD(250, 204, 21), LIME(74, 222, 128), RED(248, 80, 100);
const float PI = 3.14159265f;

sf::RenderWindow window;
sf::Font font;
sf::Vector2f mouse;
bool clicked = false;
mt19937 rng{random_device{}()};
int roll(int lo, int hi) { return uniform_int_distribution<int>(lo, hi)(rng); }

// ---------- sound: WAV built in memory, played by Windows (link with -lwinmm) ----------
extern "C" __declspec(dllimport) int __stdcall PlaySoundA(const char*, void*, unsigned long);
struct Tone {
    vector<char> wav;
    Tone(vector<float> notes, float length) {
        const int rate = 44100, count = int(rate * length);
        auto put = [&](uint32_t v, int bytes) { while (bytes--) { wav.push_back(char(v & 255)); v >>= 8; } };
        auto tag = [&](const char* t) { wav.insert(wav.end(), t, t + 4); };
        uint32_t size = uint32_t(notes.size()) * count * 2;
        tag("RIFF"); put(36 + size, 4); tag("WAVE"); tag("fmt ");
        put(16, 4); put(1, 2); put(1, 2); put(rate, 4); put(rate * 2, 4); put(2, 2); put(16, 2);
        tag("data"); put(size, 4);
        for (float f : notes)
            for (int i = 0; i < count; i++)
                put(uint16_t(int16_t(9000 * (1.f - float(i) / count) * sin(2 * 3.14159265f * f * i / rate))), 2);
    }
    void play() const { PlaySoundA(wav.data(), nullptr, 1 | 2 | 4); }  // async, no default, from memory
};

// ---------- drawing ----------
void box(float x, float y, float w, float h, sf::Color color, float r = 18) {
    sf::ConvexShape s(32);
    const float cx[4] = {x + w - r, x + r, x + r, x + w - r};
    const float cy[4] = {y + h - r, y + h - r, y + r, y + r};
    for (int i = 0; i < 32; i++) {
        float a = ((i / 8) * 90 + (i % 8) * 90.f / 7) * PI / 180;
        s.setPoint(i, {cx[i / 8] + r * cos(a), cy[i / 8] + r * sin(a)});
    }
    s.setFillColor(color);
    window.draw(s);
}
void disc(float x, float y, float r, sf::Color color) {
    sf::CircleShape c(r, 48);
    c.setOrigin({r, r});
    c.setPosition({x, y});
    c.setFillColor(color);
    window.draw(c);
}
void text(const string& s, float x, float y, unsigned size, sf::Color color = WHITE, float squeeze = 1) {
    sf::Text t(font, s, size);
    auto b = t.getLocalBounds();
    t.setOrigin({b.position.x + b.size.x / 2, b.position.y + b.size.y / 2});
    t.setPosition({x, y});
    t.setScale({squeeze, 1});
    t.setFillColor(color);
    window.draw(t);
}
// glowing button that grows on hover; returns true when clicked
bool button(const string& label, float cx, float cy, float w, float h, sf::Color color, bool on = false) {
    bool hover = sf::FloatRect({cx - w / 2, cy - h / 2}, {w, h}).contains(mouse);
    float g = hover ? 5.f : 0.f;
    if (hover || on) box(cx - w / 2 - g - 5, cy - h / 2 - g - 5, w + 2 * g + 10, h + 2 * g + 10, {color.r, color.g, color.b, 70}, 22);
    box(cx - w / 2 - g, cy - h / 2 - g, w + 2 * g, h + 2 * g, color);
    if (!on) box(cx - w / 2 - g + 3, cy - h / 2 - g + 3, w + 2 * g - 6, h + 2 * g - 6, CARD, 16);
    text(label, cx, cy, 24, on ? INK : WHITE);
    return clicked && hover;
}
// 0 rock, 1 paper, 2 scissors
void icon(int kind, float x, float y, float s) {
    if (kind == 0) {
        sf::ConvexShape rock(7);
        const float p[7][2] = {{-50, 10}, {-35, -30}, {0, -45}, {38, -32}, {52, 8}, {25, 40}, {-28, 38}};
        for (int i = 0; i < 7; i++) rock.setPoint(i, {x + p[i][0] * s, y + p[i][1] * s});
        rock.setFillColor({148, 163, 184});
        rock.setOutlineThickness(4);
        rock.setOutlineColor(WHITE);
        window.draw(rock);
    } else if (kind == 1) {
        box(x - 36 * s, y - 48 * s, 72 * s, 96 * s, WHITE, 8 * s);
        for (int i = 0; i < 5; i++) box(x - 24 * s, y + (-30 + i * 15) * s, 48 * s, 4 * s, CYAN, 2 * s);
    } else {
        for (int side : {-1, 1}) {
            sf::RectangleShape blade({12 * s, 85 * s});
            blade.setOrigin({6 * s, 65 * s});
            blade.setPosition({x, y + 8 * s});
            blade.setRotation(sf::degrees(side * 28.f));
            blade.setFillColor(WHITE);
            window.draw(blade);
            disc(x - side * 22 * s, y + 38 * s, 18 * s, PINK);
            disc(x - side * 22 * s, y + 38 * s, 9 * s, CARD);
        }
        disc(x, y + 8 * s, 6 * s, GOLD);
    }
}

struct Spark { sf::Vector2f pos, vel; float life; sf::Color color; };

int main() {
    if (!font.openFromFile("C:/Windows/Fonts/seguibl.ttf") && !font.openFromFile("C:/Windows/Fonts/arialbd.ttf")) return 1;
    const Tone clickSound({660}, 0.05f), winSound({523, 659, 784, 1047}, 0.09f), loseSound({330, 247, 165}, 0.14f);

    bool full = false;
    auto open = [&]() {
        sf::ContextSettings aa;
        aa.antiAliasingLevel = 8;
        if (full) window.create(sf::VideoMode::getDesktopMode(), "Neon Arcade", sf::State::Fullscreen, aa);
        else window.create(sf::VideoMode({1280u, 720u}), "Neon Arcade", sf::State::Windowed, aa);
        window.setFramerateLimit(60);
    };
    auto fit = [&]() {  // keep 16:9 with black bars
        float ratio = float(window.getSize().x) / window.getSize().y / (16.f / 9);
        float w = ratio > 1 ? 1 / ratio : 1, h = ratio < 1 ? ratio : 1;
        sf::View v(sf::FloatRect({0, 0}, {1280, 720}));
        v.setViewport(sf::FloatRect({(1 - w) / 2, (1 - h) / 2}, {w, h}));
        window.setView(v);
    };
    open();
    fit();

    int screen = 0, score = 0, streak = 0, best = 0;  // 0 menu, 1 higher/lower, 2 RPS, 3 numbers
    ifstream("arcade_best.txt") >> best;
    int first = 0, second = 0, mine = -1, cpu = -1, result = 0;  // result: 1 win, -1 loss, 2 tie
    vector<int> secret, picks;
    string message;
    vector<Spark> sparks;
    sf::Clock frame, total, anim, fade;
    float shake = 0;

    auto newRound = [&]() {
        result = 0; message = ""; mine = cpu = -1; picks.clear();
        first = roll(1, 20);
        do second = roll(1, 20); while (second == first);
        secret = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
        shuffle(secret.begin(), secret.end(), rng);
        secret.resize(3);  // three different digits, 0 to 9
    };
    auto go = [&](int to) { screen = to; newRound(); fade.restart(); clicked = false; };
    auto finish = [&](int r, int points, const string& why) {
        result = r; message = why; anim.restart();
        if (r == 1) { score += points + 5 * streak; streak++; winSound.play(); }
        else if (r == -1) { streak = 0; shake = 14; loseSound.play(); }
        else { score += points; clickSound.play(); }
        if (score > best) { best = score; ofstream("arcade_best.txt") << best; }
        for (int i = 0; r == 1 && i < 160; i++) {
            float a = roll(0, 359) * PI / 180, v = float(roll(120, 520));
            const sf::Color c[] = {CYAN, PINK, GOLD, LIME};
            sparks.push_back({{640, 360}, {cos(a) * v, sin(a) * v - 150}, 1.6f, c[i % 4]});
        }
    };

    while (window.isOpen()) {
        clicked = false;
        int key = -1;  // letter or digit pressed
        while (const optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            if (event->is<sf::Event::Resized>()) fit();
            if (const auto* m = event->getIf<sf::Event::MouseMoved>()) mouse = window.mapPixelToCoords(m->position);
            if (const auto* m = event->getIf<sf::Event::MouseButtonPressed>())
                if (m->button == sf::Mouse::Button::Left) { mouse = window.mapPixelToCoords(m->position); clicked = true; }
            if (const auto* t = event->getIf<sf::Event::TextEntered>())
                if (t->unicode < 128) key = tolower(int(t->unicode));
            if (const auto* k = event->getIf<sf::Event::KeyPressed>()) {
                if (k->code == sf::Keyboard::Key::Escape) go(0);
                if (k->code == sf::Keyboard::Key::F11) { full = !full; open(); fit(); }
            }
        }
        float dt = frame.restart().asSeconds(), now = total.getElapsedTime().asSeconds();

        // animated background: drifting glow orbs and a star field
        window.clear(INK);
        for (int i = 0; i < 4; i++)
            for (int ring = 6; ring > 0; ring--) {
                sf::Color c = i % 2 ? PINK : CYAN;
                c.a = 6;
                disc(200 + i * 300 + 120 * sin(now * 0.3f + i * 2), 360 + 220 * cos(now * 0.22f + i), ring * 38.f, c);
            }
        for (int i = 0; i < 70; i++)
            disc(float((i * 197) % 1280), fmod(i * 131 + now * (8 + i % 5 * 6), 720.f), 1.f + i % 3 * 0.6f, {255, 255, 255, 90});

        shake = max(0.f, shake - 40 * dt);
        float sx = shake * sin(now * 70);
        bool shown = result && anim.getElapsedTime().asSeconds() > 0.45f;

        if (screen == 0) {
            text("NEON ARCADE", 643, 133 + 6 * sin(now * 2), 92, PINK);
            text("NEON ARCADE", 640, 130 + 6 * sin(now * 2), 92);
            text("Three games. One high score.", 640, 215, 24, DIM);
            const char* names[] = {"Higher or Lower", "Rock Paper Scissors", "Guess the Numbers"};
            const sf::Color colors[] = {CYAN, PINK, GOLD};
            for (int i = 0; i < 3; i++) {
                float x = 250 + i * 390.f, y = 420 + 8 * sin(now * 2 + i);
                box(x - 170, y - 140, 340, 280, {30, 26, 66, 230}, 28);
                if (i == 0) { text("?", x - 45, y - 45, 90, CYAN); text("20", x + 40, y - 45, 70); }
                else if (i == 1) { icon(0, x - 90, y - 45, 0.7f); icon(1, x, y - 45, 0.7f); icon(2, x + 90, y - 45, 0.7f); }
                else text("7 2 9", x, y - 45, 64, GOLD);
                text(names[i], x, y + 35, 25);
                if (button("PLAY", x, y + 95, 180, 56, colors[i])) { clickSound.play(); go(i + 1); }
            }
            if (button("Quit", 640, 660, 160, 48, RED)) window.close();
            text("Esc: menu     F11: full screen", 1100, 690, 16, DIM);
        } else {
            const char* titles[] = {"HIGHER OR LOWER", "ROCK PAPER SCISSORS", "GUESS THE NUMBERS"};
            text(titles[screen - 1], 640, 55, 42);
            if (button("< Menu", 100, 50, 140, 48, DIM)) go(0);
        }

        if (screen == 1) {
            text("Will the hidden card (1 to 20) be higher or lower?", 640, 120, 22, DIM);
            float t = result ? min(1.f, anim.getElapsedTime().asSeconds() / 0.5f) : 0;
            for (int i = 0; i < 2; i++) {
                float x = 450 + i * 380.f + sx, w = 240 * (i ? fabs(cos(PI * t)) : 1.f);
                bool face = i == 0 || t > 0.5f;
                box(x - w / 2 - 6, 164, w + 12, 312, i ? PINK : CYAN, min(20.f, w / 3 + 1));
                box(x - w / 2, 170, w, 300, face ? WHITE : CARD, min(18.f, w / 3 + 1));
                text(face ? to_string(i ? second : first) : "?", x, 320, 120, face ? INK : PINK, w / 240);
            }
            if (!result) {
                bool high = button("HIGHER (H)", 500, 560, 230, 66, LIME) || key == 'h';
                bool low = button("LOWER (L)", 780, 560, 230, 66, RED) || key == 'l';
                if (high || low) {
                    bool won = high ? second > first : second < first;
                    finish(won ? 1 : -1, 10, won ? "YOU WIN!" : "YOU LOSE");
                }
            }
        } else if (screen == 2) {
            const char* names[] = {"Rock (R)", "Paper (P)", "Scissors (S)"};
            for (int side = 0; side < 2; side++) {
                float x = 380 + side * 520.f + sx;
                box(x - 150, 130, 300, 300, {30, 26, 66, 235}, 30);
                text(side ? "COMPUTER" : "YOU", x, 160, 24, side ? PINK : CYAN);
                int kind = side ? cpu : mine;
                if (result && !shown) icon(0, x, 290 + 30 * sin(anim.getElapsedTime().asSeconds() * 28), 1.5f);
                else if (kind >= 0) icon(kind, x, 290, 1.7f);
                else text("?", x, 290, 120, DIM);
            }
            text("VS", 640, 280, 54, GOLD);
            for (int i = 0; i < 3 && !result; i++)
                if (button(names[i], 370 + i * 270.f, 560, 230, 66, CYAN) || key == "rps"[i]) {
                    mine = i; cpu = roll(0, 2);
                    int d = (mine - cpu + 3) % 3;  // 1 means you beat the computer
                    finish(d == 0 ? 2 : d == 1 ? 1 : -1, d == 0 ? 2 : 10, d == 0 ? "IT'S A TIE" : d == 1 ? "YOU WIN!" : "YOU LOSE");
                }
        } else if (screen == 3) {
            text("Pick 3 different digits, in order", 640, 115, 22, DIM);
            for (int i = 0; i < 3; i++) {
                float x = 500 + i * 140.f + sx;
                box(x - 55, 150, 110, 130, GOLD);
                box(x - 50, 155, 100, 120, CARD, 16);
                text(i < int(picks.size()) ? to_string(picks[i]) : "_", x, 215, 64);
                disc(x, 340, 46, shown ? GOLD : CARD);
                text(shown ? to_string(secret[i]) : "?", x, 340, 46, shown ? INK : DIM);
            }
            if (!result) {
                for (int n = 0; n < 10; n++) {
                    bool used = count(picks.begin(), picks.end(), n) > 0;
                    bool hit = button(to_string(n), 208 + n * 96.f, 460, 76, 70, CYAN, used) || key == '0' + n;
                    if (hit && !used && picks.size() < 3) { picks.push_back(n); clickSound.play(); }
                }
                if ((button("Erase", 500, 570, 200, 58, RED) || key == 8) && !picks.empty()) picks.pop_back();
                if (picks.size() == 3 && (button("GUESS", 780, 570, 200, 58, LIME) || key == 13)) {
                    int match = 0;
                    for (int p : picks) match += int(count(secret.begin(), secret.end(), p));
                    if (picks == secret) finish(1, 100, "JACKPOT! Exact order");
                    else if (match == 3) finish(1, 40, "All 3 match, wrong order");
                    else if (match == 2) finish(1, 15, "Two numbers match");
                    else if (match == 1) finish(2, 5, "One number matches");
                    else finish(-1, 0, "No matches");
                }
            }
        }

        if (screen) {
            text("SCORE " + to_string(score), 180, 670, 30, GOLD);
            text("STREAK " + to_string(streak), 640, 670, 30, streak ? LIME : DIM);
            text("BEST " + to_string(best), 1100, 670, 30, PINK);
            if (shown) {
                text(message, 640, screen == 3 ? 450.f : 505.f, 48, result == 1 ? LIME : result == -1 ? RED : GOLD);
                if (button("Play again (Enter)", 640, 580, 300, 66, CYAN) || key == 13) { clickSound.play(); newRound(); }
            }
        }

        for (Spark& s : sparks) {
            s.vel.y += 500 * dt;
            s.pos += s.vel * dt;
            s.life -= dt;
            sf::Color c = s.color;
            c.a = uint8_t(255 * max(0.f, min(1.f, s.life)));
            disc(s.pos.x, s.pos.y, 4, c);
        }
        sparks.erase(remove_if(sparks.begin(), sparks.end(), [](const Spark& s) { return s.life <= 0; }), sparks.end());

        float f = fade.getElapsedTime().asSeconds() / 0.35f;
        if (f < 1) {
            sf::RectangleShape veil({1280, 720});
            veil.setFillColor({12, 10, 32, uint8_t(255 * (1 - f))});
            window.draw(veil);
        }
        window.display();
    }
}
