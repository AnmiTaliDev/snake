#ifndef LANG_H
#define LANG_H

#include <libintl.h>
#define _(str) gettext(str)

typedef enum { LANG_EN = 0, LANG_RU, LANG_COUNT } Language;

void InitLocale(void);
void SetLanguage(Language lang);

#endif // LANG_H
