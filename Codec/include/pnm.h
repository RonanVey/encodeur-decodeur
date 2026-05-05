#ifndef PNM_H
#define PNM_H


typedef struct {
	size_t width;
	size_t height;
	size_t layer;
	unsigned char *pixmap;
	char MagicNumber[3];
	size_t maxValeur;
} Image;

int check_file(char *filepath, char *category, char *format, char *encoding);
int read_image(Image *img,const char *path_to_file);
int write_image(Image* img, char *path_to_file);

#endif