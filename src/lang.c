#if !defined(_WIN32)
#define _POSIX_C_SOURCE 200112L
#endif
#include "lang.h"
#include <locale.h>
#include <stdlib.h>
#include <stdio.h>

#ifndef LOCALEDIR
#define LOCALEDIR "/usr/share/locale"
#endif

void InitLocale(void) {
    setlocale(LC_ALL, "");
    bindtextdomain("snake", LOCALEDIR);
    bind_textdomain_codeset("snake", "UTF-8");
    textdomain("snake");
}

void SetLanguage(Language lang) {
    const char* locale   = (lang == LANG_RU) ? "ru_RU.UTF-8" : "en_US.UTF-8";
    const char* language = (lang == LANG_RU) ? "ru"          : "en";

#ifdef _WIN32
    _putenv_s("LANG",     locale);
    _putenv_s("LANGUAGE", language);
#else
    setenv("LANG",     locale,   1);
    setenv("LANGUAGE", language, 1);
#endif

    setlocale(LC_ALL, "");

    // GNU gettext caches the catalog; bump the counter to force a reload.
#if defined(__GLIBC__)
    { extern int _nl_msg_cat_cntr; ++_nl_msg_cat_cntr; }
#endif

    textdomain("snake");
}
