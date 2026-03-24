#!/usr/bin/env python3
"""Copy a compiled .mo file into the locale directory tree expected by gettext.

Usage: copy_mo.py <src.mo> <locale_root> <lang> <stamp_out>
  locale_root/lang/LC_MESSAGES/snake.mo  is the destination.
"""
import os, shutil, sys

src   = sys.argv[1]
root  = sys.argv[2]
lang  = sys.argv[3]
stamp = sys.argv[4]

dest_dir = os.path.join(root, lang, "LC_MESSAGES")
os.makedirs(dest_dir, exist_ok=True)
shutil.copy(src, os.path.join(dest_dir, "snake.mo"))
open(stamp, "w").close()
