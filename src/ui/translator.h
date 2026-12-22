// src/ui/translator.h
// ajustes del lang para volverlo UTF-8

#ifndef UI_TRANSLATOR_H
#define UI_TRANSLATOR_H

#include <string>
#include <vector>
#include <unordered_map>
#include <shared_mutex>
#include <initializer_list>


size_t utf8_width(const std::string& s);
std::string strip_ansi(const std::string& s);

size_t visible_width(const std::string& with_ansi);
std::string pad_to(const std::string& text_plain, size_t target_cols);

std::string truncate_utf8(const std::string& s, size_t max_cols);

class Translator {
  public:
    static Translator& instance();

    bool load(const std::string& lang_code);
    std::string t(const std::string& key) const;
    std::string t(const std::string& key, std::initializer_list<std::string> args) const;
    const std::string& currentLang() const;
    std::vector<std::string> availableLangs() const;
    
    static std::string detectSystemLanguage();
    static std::string getNativeLanguageName(const std::string& code);
    static std::string translationsDir();

  private:
    Translator() = default;
    Translator(const Translator&) = delete;
    Translator& operator=(const Translator&) = delete;

    std::unordered_map<std::string, std::string> strings_;
    std::string current_ = "es";
    mutable std::shared_mutex mtx_;
};

inline Translator& TR() {
    return Translator::instance();
}

#endif // UI_TRANSLATOR_H