# Neovim

The first thing to realize, is that there is an INSERT and a NORMAL mode.
You enter the INSERT mode by typing the `i` key and go back to the NORMAL
mode by typing the `ESC` key.

The next thing is to realize how to enter and exit nvim.
To enter nvim type `nvim` in the terminal. To open a project go into the
directory and type `nvim .`. To close a window or if only one window exists
type `:q`. If you have done some changes and do not want to save it type `:q!`.
If you want to exit and save it type `:wq`. To just save type `:w`.
To close all windows and quit neovim type `:qa`. 

If you want to open a specific file type `:e <PATH_TO_FILE>`.

In Neovim's command-line mode (:), ! is the external shell escape operator
- it tells Neovim to pass everything after ! directly to your system shell
instead of treating it as build-in Neovim command. For example to launch
an executable you type `:!./build/change` or to use make `:!make format`.

## Jump to header definition files
Press `gf` (go to file) while having the cursor in NORMAL mode 
over the f.e. <stdint.h>. To return press `Ctrl+o`.

## Man pages
You can type `:Man` to open the man pages directly.
Even better you can in NORMAL mode move the cursor to a function and then
type `K` to go directly to that man page!

## Neovim Tree

Type `:NvimTreeToggle` to open the navigation window.

## Windows

- Make a vertical split: `CTRL+W`, then v [or :vsp]
- Make a horizontal split: `CTRL+W`, then s [or :sp]
- Move and select windows: `CTRL+W`, then cursor keys

More info: Type command `:help CTRL-W`.
