# pragma once
# include "includes.h"
# include "sql_readers.h"
# include "sql_writers.h"
# include "functions.h"
# include "maths.h"




tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>
get_all_WB() {
    int n = get_matrices_count();

    tuple<Eigen::MatrixXf, Eigen::VectorXf>
        one_WB;
    vector<Eigen::MatrixXf> weights;
    vector<Eigen::VectorXf> biases;
    Eigen::MatrixXf w;
    Eigen::VectorXf b;

    for (int i = 0; i < n; i++) {
        one_WB = get_WB(i);
        tie(w, b) = one_WB;

        weights.push_back(w);
        biases.push_back(b);
    }


    tuple<vector<Eigen::MatrixXf>, vector<Eigen::VectorXf>>
        ans = make_tuple(weights, biases);
    return ans;
}





// Номер русской буквы по её Unicode-коду: 1..33, или 0, если не буква.
// Порядок: а=1, б=2, ..., е=6, ё=7, ж=8, ..., я=33.
// не имеет значения, строчная или заглавная
int russianLetterNumber(char32_t cp) {
    if (cp >= 0x0430 && cp <= 0x0435) return static_cast<int>(cp - 0x0430) + 1;  // а..е
    if (cp == 0x0451)                 return 7;                                  // ё
    if (cp >= 0x0436 && cp <= 0x044F) return static_cast<int>(cp - 0x0436) + 8;  // ж..я
    // заглавные
    if (cp >= 0x0410 && cp <= 0x0415) return static_cast<int>(cp - 0x0410) + 1;  // А..Е
    if (cp == 0x0401)                 return 7;                                  // Ё
    if (cp >= 0x0416 && cp <= 0x042F) return static_cast<int>(cp - 0x0416) + 8;  // Ж..Я
    return 0;
}





// Минимальный декодер UTF-8 -> Unicode code points.
vector<char32_t> utf8ToCodepoints(const string& s) {
    vector<char32_t> out;
    out.reserve(s.size());
    size_t i = 0, n = s.size();
    while (i < n) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        char32_t cp = 0;
        int extra = 0;
        if (c < 0x80) { cp = c;         extra = 0; }
        else if ((c & 0xE0) == 0xC0) { cp = c & 0x1F;  extra = 1; }
        else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F;  extra = 2; }
        else if ((c & 0xF8) == 0xF0) { cp = c & 0x07;  extra = 3; }
        else { ++i; continue; } // некорректный байт — пропускаем
        if (i + extra >= n) break;
        bool ok = true;
        for (int k = 1; k <= extra; ++k) {
            unsigned char cc = static_cast<unsigned char>(s[i + k]);
            if ((cc & 0xC0) != 0x80) { ok = false; break; }
            cp = (cp << 6) | (cc & 0x3F);
        }
        i += extra + 1;
        if (ok) out.push_back(cp);
    }
    return out;
}





// Превращает слово в Eigen::VectorXf длины 20:
// v[i] = номер_буквы / 33.0 для первых букв, остальное — нули.
// Если букв больше 20 — лишние отбрасываются.
Eigen::VectorXf word_to_vec(const string& word) {
    constexpr int   kLen = 20;
    constexpr float kAlpha = 33.0f;

    //printf("word: %s\n", word);

    Eigen::VectorXf v = Eigen::VectorXf::Zero(kLen);

    auto cps = utf8ToCodepoints(word);
    int pos = 0;
    for (char32_t cp : cps) {
        if (pos >= kLen) break;
        int num = russianLetterNumber(cp);
        if (num == 0) continue;         // не русская буква — пропускаем
        v(pos++) = static_cast<float>(num) / kAlpha;
    }

    //cout << "vec: " << v << endl;;

    return v;
}





string vec_index_to_word(int index) {
    if (index == 0) { return "сущ"; }
    else if (index == 1) { return "прил"; }
    else if (index == 2) { return "числ"; }
    else if (index == 3) { return "мм"; }
    else if (index == 4) { return "глаг"; }
    else if (index == 5) { return "нар"; }
    else if (index == 6) { return "прич"; }
    else if (index == 7) { return "дееприч"; }
    else if (index == 8) { return "союз"; }
}





string best_ans(Eigen::VectorXf vec) {
    int index;
    vec.maxCoeff(&index);

    return vec_index_to_word(index);
}





int best_ans_index(Eigen::VectorXf vec) {
    int index;
    vec.maxCoeff(&index);

    return index;
}





string rand_ans(Eigen::VectorXf vec) {
    vector<float> ranges;
    ranges.push_back(0);

    int n = vec.size();
    for (int i = 0; i < n-1; i++) {
        ranges.push_back(ranges[i] + vec[i]);
    }
    ranges.push_back(1);

    float r = ((float)rand() / (RAND_MAX));
    for (int i = 0; i < n; i++) {
        if ((r >= ranges[i]) && (r <= ranges[i + 1])) {
            return vec_index_to_word(i);
        }
    }
}