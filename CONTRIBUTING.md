# Contributing

## Bugs and suggestions

Open an issue with a description of the problem and steps to reproduce.

## Adding a language

1. Generate the template:
   ```
   xgettext -f po/POTFILES -o po/snake.pot --from-code=UTF-8
   ```
2. Create a `.po` file for the new language, e.g. German:
   ```
   msginit -l de -o po/de.po -i po/snake.pot
   ```
3. Translate the strings in `po/de.po`.
4. Add `'de'` to the `languages` list in `meson.build`:
   ```meson
   foreach lang : ['ru', 'de']
   ```

## Pull requests

1. Fork the repository.
2. Branch off `main`.
3. Make sure the code builds without warnings (`warning_level=3`).
4. If you add UI strings, add them to `po/ru.po` and regenerate the template:
   ```
   xgettext -f po/POTFILES -o po/snake.pot --from-code=UTF-8
   ```
5. Open a PR with a description of your changes.

## Code style

- C99, no compiler extensions.
- Functions — `PascalCase`, variables — `camelCase`.
- Do not add error handling for situations that cannot occur.
