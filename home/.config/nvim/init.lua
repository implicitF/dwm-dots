-- Neovim on the T14: Tokyo Night, see-through like the terminal
vim.g.mapleader = " "
local o = vim.opt
o.number = true; o.relativenumber = true; o.cursorline = true; o.termguicolors = true
o.expandtab = true; o.shiftwidth = 2; o.tabstop = 2; o.smartindent = true
o.ignorecase = true; o.smartcase = true; o.scrolloff = 6; o.wrap = false
o.clipboard = "unnamedplus"; o.undofile = true; o.signcolumn = "yes"; o.mouse = "a"
require("tokyonight").setup({ style = "night", transparent = true, styles = { sidebars = "transparent", floats = "dark" } })
vim.cmd.colorscheme("tokyonight")
local map = vim.keymap.set
map("n", "<leader>w", "<cmd>write<cr>", { desc = "save" })
map("n", "<leader>q", "<cmd>quit<cr>", { desc = "quit" })
map("n", "<leader>e", "<cmd>Explore<cr>", { desc = "files" })
map("n", "<Esc>", "<cmd>nohlsearch<cr>")
