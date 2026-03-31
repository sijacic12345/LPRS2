

#include "common.hpp"

u8 segm_lookup[] = {
//    pgfedcba
	0b00111111, // 0
	0b00000110, // 1
	0b01011011, // 2
	0b01001111, // 3
	0b01100110, // 4
	0b01101101, // 5
	0b01111101, // 6
	0b00000111, // 7
	0b01111111, // 8
	0b01101111  // 9
};

void set_segm(int num,int led_mux){
	u8 segment=segm_lookup[num];
	u8 mask=0b00000001;
	led.mux_digit=led_mux;
	led.n_segm_a=~((segment>>0) & mask);
	led.n_segm_b=~((segment>>1) & mask);
	led.n_segm_c=~((segment>>2) & mask);
	led.n_segm_d=~((segment>>3) & mask);
	led.n_segm_e=~((segment>>4) & mask);
	led.n_segm_f=~((segment>>5) & mask);
	led.n_segm_g=~((segment>>6) & mask);
	led.n_segm_dp=~((segment>>7) & mask);
}


void setup() {
	Serial.begin(115200);
	Serial.println(__FILE__);

	led.odd_0 = wide_bool(DDR_OUT);
	led.odd_1 = wide_bool(DDR_OUT);
	led.odd_2 = wide_bool(DDR_OUT);

	pb.idd_0 = wide_bool(DDR_IN);
	pb.idd_1 = wide_bool(DDR_IN);
	
	led.mux_color_or_segm = SEGM;
	
	// 0
	led.n_segm_a = 0;
	led.n_segm_b = 0;
	led.n_segm_c = 0;
	led.n_segm_d = 0;
	led.n_segm_e = 0;
	led.n_segm_f = 0;
	led.n_segm_g = 1;
	led.n_segm_dp = 1;

}

static u8 cnts[4]={0,0,0,0}; // sec*10, sec, sec/10, sec/100

void loop() {

	//u8 back=pb.left;

	if(pb.up==1){
		cnts[0]=0;
		cnts[1]=0;
		cnts[2]=0;
		cnts[3]=0;	
	}

	if(pb.left==1){
		if(cnts[2]!=0){
			cnts[2]--;
			delay(100);
		}
	}

	while(pb.down==1){
		delay(10);
		set_segm(cnts[3],0);
		delay(1);
		set_segm(cnts[2],1);
		delay(1);
		set_segm(cnts[1],2);
		delay(1);
		set_segm(cnts[0],3);
		delay(7);
	}
	
	cnts[3]++;
	set_segm(cnts[3],0);
	delay(1);
	set_segm(cnts[2],1);
	delay(1);
	set_segm(cnts[1],2);
	delay(1);
	set_segm(cnts[0],3);
	delay(7);
	
	if(cnts[3]==10){
		cnts[3]=0;
		cnts[2]++;
		
		if(cnts[2]==10){
			cnts[2]=0;
			cnts[1]++;
			
			if(cnts[1]==10){
				cnts[1]=0;
				cnts[0]++;
				
				if(cnts[0]==10){
					cnts[0]=0;
					cnts[1]=0;
					cnts[2]=0;
					cnts[3]=0;		
				}	
			}
		}
	}
	//delay(100);

	//led.mux_digit++;
}
