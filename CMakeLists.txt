cmake_minimum_required(VERSION 3.10)
project(ShopFlow C)

set(CMAKE_C_STANDARD 99)

add_executable(shopflow menu.c utils.c produit.c client.c commande.c statistique.c initialisation.c)

target_compile_options(shopflow PRIVATE -Wall -Wextra)
