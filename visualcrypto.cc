#include <netpbm/pgm.h>
#include <string>
#include <cstdio>
#include <getopt.h>

int main(int argc, char** argv)
{
	std::string infile;
	long seed = 0;
	int zoom = 2;
	int a = 0;
	while( (a = getopt(argc, argv, "s:i:z:h")) != -1)
	{
		switch(a)
		{
			case 's' : seed = strtol(optarg, nullptr, 0); break;
			case 'i' : infile = optarg; break;
			case 'z' : zoom = strtol(optarg, nullptr, 0); break;
			case 'h' :
			case '?' : 
				fprintf(stderr, "Usage: visualcrypto [-s seed] [-z zoom] -i input_file\n");
				return 1;
		}
	}
	
	if(infile.empty())
	{
		fprintf(stderr, "Infile not set! \n");
		return 2;
	}
	
	if(zoom<1 || zoom>10)
	{
		fprintf(stderr, "Zoom shall be between 1...10.\n");
		return 2;
	}
	
	if(seed) {
		fprintf(stderr, "Seed: %lu.\n", seed);
		srand48(seed);
	}
	
	
	FILE* fi = fopen(infile.c_str(), "rb");
	int w = 0, h=0;
	gray maxval = 0;
	
	gray** img = pgm_readpgm(fi, &w, &h, &maxval);
	fclose(fi);
	
	gray** out0 = pgm_allocarray(w*zoom, h*zoom);
	gray** out1 = pgm_allocarray(w*zoom, h*zoom);

	int ab = drand48()<0.5;
	for(int y=0; y<h; ++y)
	for(int x=0; x<w; ++x)
	{
		const bool black = img[y][x] < maxval/2;
		
		for(int dy=0; dy<zoom; ++dy)
		for(int dx=0; dx<zoom; ++dx)
		{
			const unsigned oy = y*zoom + dy;
			const unsigned ox = x*zoom + dx;
			if(ox%2 == 0 && oy%2 == 0) {
				ab = drand48()<0.5;
			}
			
			out0[oy][ox] = (ox+oy+ab)%2 ? 255 : 0;
			out1[oy][ox] = (ox+oy+ab+black)%2 ? 255 : 0;
		}
	}
	
	for(int y=0; y<20; ++y)
	for(int x=0; x<20-y; ++x)
	{
		out0[y][x] = 0;
		out1[y][x] = (x<18-y) ? 255 : 0;
	}
	
	for(int x=0; x<w*zoom; ++x)
	{
		out0[0][x] = out0[1][x] = out1[0][x] = out1[1][x] = 0;
	}

	for(int y=0; y<h*zoom; ++y)
	{
		out0[y][0] = out0[y][1] = out1[y][0] = out1[y][1] = 0;
	}
	
	
	const std::string left = "left_" + infile;
	FILE* fo = fopen(left.c_str(), "wb");
	pgm_writepgm(fo, out0, w*zoom, h*zoom, 255, RPGM_FORMAT);
	fclose(fo);

	const std::string right = "right_" + infile;
	fo = fopen(right.c_str(), "wb");
	pgm_writepgm(fo, out1, w*zoom, h*zoom, 255, RPGM_FORMAT);
	fclose(fo);

}
