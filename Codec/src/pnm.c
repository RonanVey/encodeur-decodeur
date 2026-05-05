#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pnm.h"
int check_file(char *filepath, char *category, char *format, char *encoding){
	char cmd[512];
	sprintf(cmd,"file -ib %s",filepath);
	FILE *fp=popen(cmd,"r");
	if (!fp){
		return 0;
	}
	char buf[1024]="";
	fgets(buf,1000,fp);
	buf[strcspn(buf,"\n")]='\0';
	pclose(fp);
	

	char *nouv_category = strtok(buf,"/");
	if (strcmp(nouv_category,category)!=0){
		return 0;
	}
	char *nouv_format = strtok(NULL,";");
	if (strcmp(nouv_format,format)!=0){
		return 0;
	}
	char *vide = strtok(NULL,"=");
	char *nouv_encoding=strtok(NULL,"=");
	if (strcmp(nouv_encoding,encoding)!=0){
		return 0;
	}

	return 1;

}
int read_image(Image *img,const char *path_to_file){

		char cmd[512];
		sprintf(cmd, "convert %s image.pnm", path_to_file);
		system(cmd);


		FILE *pnmfp = fopen("image.pnm","rb");
		if (!pnmfp){
			return 0;
		}

		fscanf(pnmfp,"%2s",img->MagicNumber);
		if (img->MagicNumber[1]=='5'){
			img->layer=1;
		}else if (img->MagicNumber[1]=='6'){
			img->layer=3;
		}else{
			return 0;
		}
		fscanf(pnmfp,"%zu %zu",&(img->width),&(img->height));
		fscanf(pnmfp,"%zu",&(img->maxValeur));
		fgetc(pnmfp);

		
		int pixel=img->layer;
		int total=img->height*img->width*pixel;
		img->pixmap=malloc(total);
		fread(img->pixmap,1,total,pnmfp);
	
	
	return 1;
	}


int write_image(Image* img, char *path_to_file){
	FILE *pnmfp=fopen(path_to_file,"wb");
	if (!pnmfp){
		return 0;
	}
	int pixel=img->layer;

	int total=img->height*img->width*pixel;
	fprintf(pnmfp,"%s\n",img->MagicNumber);
	fprintf(pnmfp,"%zu %zu\n%zu\n",img->width,img->height,img->maxValeur);
	fwrite(img->pixmap,1,total,pnmfp);
	return 1;
	
	
}

void negative_image(Image *img){
	int pixel=img->layer;
	int total=img->height*img->width*pixel;
	for (size_t i =0;i<total;i++){
		img->pixmap[i]=255 - (img->pixmap[i]);
	}
	

}