#include <stdio.h>
#include <stdlib.h>
#include "pnm.h"
#include "bitstream.h"

static void amplitude(Image *img,int *tab){
	int pixel=img->layer;
	int total=img->height*img->width*pixel;

	if (img->layer==1){
		int premier = img->pixmap[0]/2;
		tab[0] = premier;
		for(int i = 1 ;i < total ; i++){
		int transf = img->pixmap[i]/2;
		tab[i] = transf - premier; 
		premier = transf;	
	}

	}else{
		int premierR = img->pixmap[0] / 2;
    	int premierG = img->pixmap[1] / 2;
    	int premierB = img->pixmap[2] / 2;

		tab[0] = premierR;
		tab[1] = premierG;
		tab[2] = premierB;

		for (int i = 3; i < total; i += 3) {
			int r = img->pixmap[i] / 2;
			int g = img->pixmap[i + 1] / 2;
			int b = img->pixmap[i + 2] / 2;

			tab[i]     = r - premierR;
			tab[i + 1] = g - premierG;
			tab[i + 2] = b - premierB;

			premierR = r;
			premierG = g;
			premierB = b;
		}
	}


}
static void repliement(int *tab, uchar *tab2,size_t total){
	
	for(int i = 0 ; i < total ;i++){
		int x = tab[i];
		if (x<0){
			tab2[i]=(uchar)(-2*x -1);
			
		}else {
			tab2[i]= (uchar)(2*x);
		}
	}
}


static void encode_vlc(uchar * tab, int total, BitStream *b){
	for (int i = 0 ; i<total;i++){
		uchar x = tab[i];
		if (x<2){
			int binf = 0;
			int y = x - binf;
			pushbits(0b0,1,b);
			pushbits(y,1,b);

		}else if (x<6){
			int binf = 2;
			int y =  x - binf;
			pushbits(0b10,2,b);
			pushbits(y,2,b);


		}else if (x<22){
			int binf = 6;
			int y =  x - binf;
			pushbits(0b110,3,b);
			pushbits(y,4,b);

		}else{
			int binf = 22;
			int y =  x - binf;
			pushbits(0b111,3,b);
			pushbits(y,8,b);

		}
	}

}

int pnmtodif(const char* pnminput, const char* difoutput,int verbeux){
	if (verbeux) {
		printf("Start encodage\n");
		printf("Lecture du fichier : %s\n",pnminput);
	}

    Image img;
    int r = read_image(&img,pnminput);
	if (!r){
		fprintf(stderr,"Impossible de lire l'image\n");
		return 1;
	}
	if (verbeux){
		printf("Image chargee : %zu %zu,%zu layers\n" ,img.width,img.height,img.layer);
		printf("Taille : %zu octets\n",img.width*img.height*img.layer);
	}
	FILE *f = fopen(difoutput,"wb");
	if (!f){
		free(img.pixmap);
		return 1;
	}

	size_t w =	img.width;
	size_t h = img.height;
	size_t layer = img.layer;
	size_t total = w*h * layer;
	int *diff = (int*)malloc(sizeof(int)*total);
	if (!diff){
		free(img.pixmap);
		free(diff);
		fclose(f);
		return 1;
	}

	uchar * replie = (uchar*)malloc(sizeof(uchar)*total);
	if (!replie){
		free(img.pixmap);
		free(replie);
		free(diff);
		fclose(f);
		return 1;
	}
	if (verbeux){
		printf("Calcul des amplitudes et repliement \n");
	}
	amplitude(&img,diff);
	repliement(diff,replie,total);
	unsigned short first = (unsigned short)diff[0];
	unsigned short  magic;
	unsigned short w2 = (unsigned short)w;
	unsigned short h2 = (unsigned short)h;
	if (layer == 1)
		magic = 0xD1FF;
	else
		magic = 0xD3FF;
	fwrite(&magic, sizeof(unsigned short), 1, f);
	fwrite(&w2,sizeof(unsigned short),1,f);
	fwrite(&h2,sizeof(unsigned short),1,f);

	fputc(4, f);   
	fputc(1, f);
	fputc(2, f);
	fputc(4, f);
	fputc(8, f);
	
	if (layer==1){
		fwrite(&first, sizeof(unsigned char), 1, f);
	}else {
		unsigned char firstRGB[3];
		firstRGB[0] = (unsigned char)diff[0];
		firstRGB[1] = (unsigned char)diff[1];
		firstRGB[2] = (unsigned char)diff[2];
    fwrite(firstRGB, sizeof(unsigned char), 3, f);
	}
	

	
	size_t buf_size = (size_t)(total*1.375);
	uchar * buf = (uchar*)calloc(buf_size,1);
	if (!buf){
		printf("Probleme  du buffer fin de programme^n");
		free(img.pixmap);
		free(buf);
		free(replie);
		free(diff);
		fclose(f);
		return 1;
	}
	BitStream b;
	b.ptr=buf;
	b.cap=8;
	encode_vlc(replie + layer, total - layer, &b);
	if (verbeux){
		printf("Encodage VLC\n");
	}
	size_t utilise = (size_t)(b.ptr - buf);
	if (b.cap!=8) utilise+=1;
	fwrite(buf,1,utilise,f);
	if (verbeux){
		printf("Taille des donnee compressee : %zu octets\n",utilise);
		printf("Fichier ecrit : %s \n",difoutput);
		double taille_originale = (double)total;
		double taille_fichier_dif = (double)utilise +11.0 + (double)layer;
		double bits = (taille_fichier_dif*8)/(double)(img.width*img.height);
		double ratio = (taille_fichier_dif/taille_originale)*100;
		printf("Cout moyen : %f bits par pixel ",bits);
		printf("Taux de compression : %f \n",ratio);
		printf("Encodage fini\n");

		
	}
	free(buf);
    free(replie);
    free(diff);
    fclose(f);
    free(img.pixmap);
    return 0;
}

static void deamplitude(int* tab, size_t total,size_t layer){
	for (size_t i = layer ; i < total ; i++){
		tab[i] = tab[i-layer] + tab[i];
	}
	for (int i = 0 ; i < total ; i++){
		tab[i] = tab[i]*2;
	}


}

static int depliement(int x){
	if (x%2 == 1)
		return -((x + 1)/2);
	else
		return x/2;
}


static void decode_vlc(BitStream* b, int* dest, size_t count,unsigned char number_bits[]){
	int offsets[4];
    offsets[0] = 0;
    offsets[1] = offsets[0] + (1 << number_bits[0]);
    offsets[2] = offsets[1] + (1 << number_bits[1]);
    offsets[3] = offsets[2] + (1 << number_bits[2]);
	for (int i = 0 ; i < count ; i ++){
		int intervalle;
		int offset;
		unsigned char bit;

		pullbits(b,&bit,1);
		if(bit == 0){
			intervalle = 0;
			offset = offsets[0];
		}
		else {
			pullbits(b,&bit,1);
			if (bit == 0){ 
				intervalle = 1;
				offset = offsets[1];
			}
			else {
				pullbits(b,&bit,1);
				if (bit == 0){ 
					intervalle = 2;
					offset = offsets[2];
				}
				else{ 
					intervalle = 3;
					offset = offsets[3];
				}
			}

		}
		unsigned char nbits = number_bits[intervalle];
		unsigned char val = 0;
		pullbits(b,&val,nbits);
		unsigned char val_d = val + offset;
		dest[i] = depliement(val_d);
	}
}
int diftopnm(const char* difinput, const char* pnmoutput,int verbeux){
	if (verbeux){
		printf("Start decodage \n");
		printf("Lecture fichier DIF : %s\n",difinput);
	}


	FILE* f = fopen(difinput,"rb");
	unsigned short magic_number;
	if (fread(&magic_number,sizeof(unsigned short),1,f) != 1){
		printf("erreur du magic number");
		fclose(f);
		return 1;
	}
	size_t layer = 0;
	if (magic_number == 0xD1FF)
		layer = 1;
	else if (magic_number == 0xD3FF)
		layer = 3;
	else{
		printf("fichier invalide\n");
		if (verbeux){
			printf("Magic Number invalide FIN DU FICHIER\n");
		}
		fclose(f);
		return 1;
	}

	unsigned short width,height;
	if(fread(&width,sizeof(unsigned short),1,f) != 1){
		printf("impossible de lire width");
		fclose(f);
		return 1;
	}
	if(fread(&height,sizeof(unsigned short),1,f) != 1) {
		printf("impossible de lire height");
		fclose(f);
		return 1;
	}
	if (verbeux){
		printf("Dimension : %hu %hu , %zu layer\n",width,height,layer);
	}
	unsigned char number_lvl;
	if (fread(&number_lvl,1,1,f) !=1) {
		printf("impossible de lire le niveau");
		fclose(f);
		return 1;
	}
	unsigned char number_bits[4];
	
	if (fread(&number_bits,1,4,f) != 4){
		fclose(f);
		return 1;
	}

	size_t total = width*height*layer;
	int * tmp_ImgDif = (int*)malloc(sizeof(int)*total);
	

	for (int i = 0 ; i < layer ; i++){
		unsigned char first;
		if (fread(&first,1,1,f) != 1){
			free(tmp_ImgDif);
			fclose(f);
			return 1;
		}
		tmp_ImgDif[i] = first;
	}

	size_t taille_total = (size_t)total*1.375;
	unsigned char* buffer = malloc(taille_total);
	fread(buffer,1,total*1.375,f);
	fclose(f);

	if (verbeux){
		printf("%zu octets lu par le buffer \n",taille_total);
	}
	BitStream b;
	b.cap = 8;
	b.ptr = buffer;
	if (verbeux){
		printf("Debut decodage VLC \n");
	}
	decode_vlc(&b,tmp_ImgDif+layer,total-layer,number_bits);
	deamplitude(tmp_ImgDif,total,layer);
	FILE* f_out = fopen(pnmoutput, "wb");
	if (!f_out){
		printf("erreur lors de la creation du fichier");
		free(tmp_ImgDif);
		free(buffer);
		return 1;
	}
	if (layer == 1)
		fprintf(f_out, "P5\n%hu %hu\n255\n",width,height);
	else
		fprintf(f_out, "P6\n%hu %hu\n255\n",width,height);
	for (size_t i = 0 ; i < total; i++){
		int val = tmp_ImgDif[i];
		if (val < 0)
			val = 0;
		if (val >255)
			val = 255;
		unsigned char pixel = (unsigned char)val;
		fwrite(&pixel,1,1,f_out);
	}
	if (verbeux){
		printf("Image PNM ecrit : %s\n",pnmoutput);
		printf("Decodage fini \n");
	}
	fclose(f_out);
	free(tmp_ImgDif);
	free(buffer);
	return 0;
}
