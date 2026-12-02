default:
	gcc -o kostex kostex.c -I/usr/include/cairo -I/usr/include/freetype2 -I/usr/include/libpng16 -I/usr/include/pixman-1 -lcairo -lm -g
	./kostex > /tmp/kostex_params.txt
	cat /tmp/kostex_params.txt
	./kostex_3d.sh /tmp/kostex_params.txt
	ls *.svg | xargs -I ^ -P 4 ./process.sh ^

test:
	gcc -o kostex kostex.c -I/usr/include/cairo -I/usr/include/freetype2 -I/usr/include/libpng16 -I/usr/include/pixman-1 -lcairo -lm -g
	./kostex
	viewnior kostex_petal.svg
