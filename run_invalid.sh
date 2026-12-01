#!/bin/bash
# Lance chaque map invalide. Attendu : message "Error", exit code 1, pas de fenetre.
# exit 124 = le programme est reste ouvert (timeout) => la map a ete acceptee a tort.
for f in maps/invalid/*; do
	echo "=== $f"
	timeout 2 ./cub3D "$f"
	code=$?
	if [ $code -eq 124 ]; then echo ">>> ACCEPTEE A TORT (fenetre ouverte)"; fi
	echo "exit=$code"
done
