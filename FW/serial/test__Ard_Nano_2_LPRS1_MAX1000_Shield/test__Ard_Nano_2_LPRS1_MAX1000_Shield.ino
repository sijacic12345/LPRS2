#include "common.hpp"

void setup() {
	Serial.begin(115200);
	Serial.println(__FILE__);

	led.odd_0 = wide_bool(DDR_OUT);
	led.odd_1 = wide_bool(DDR_OUT);
	led.odd_2 = wide_bool(DDR_OUT);

	pb.idd_0 = wide_bool(DDR_IN);
	pb.idd_1 = wide_bool(DDR_IN);
	
	led.n_col_0 = 1;
	led.n_col_1 = 1;
	led.n_col_2 = 1;
	led.n_col_3 = 1;
	led.n_col_4 = 1;
	led.n_col_5 = 1;
	led.n_col_6 = 1;
	led.n_col_7 = 1;
}

char boja;
int x,y;

void loop() {
	delay(1000/25); // [ms]

	static u8 col = 0;
	// turn off all
	led.n_col_0 = 1;
	led.n_col_1 = 1;
	led.n_col_2 = 1;
	led.n_col_3 = 1;
	led.n_col_4 = 1;
	led.n_col_5 = 1;
	led.n_col_6 = 1;
	led.n_col_7 = 1;
	// set appropriate colon.
	switch(col){
	case 0:
		led.n_col_0 = 0;
		break;
	case 1:
		led.n_col_1 = 0;
		break;
	case 2:
		led.n_col_2 = 0;
		break;
	case 3:
		led.n_col_3 = 0;
		break;
	case 4:
		led.n_col_4 = 0;
		break;
	case 5:
		led.n_col_5 = 0;
		break;
	case 6:
		led.n_col_6 = 0;
		break;
	case 7:
		led.n_col_7 = 0;
		break;
	}


	Serial.print("Unesi boju(R,G,B):");
	while(Serial.available()==0){}
	boja=Serial.read();
	Serial.println(boja);
	
	if(boja=='r' || boja=='R'){
		led.mux_color_or_segm=0;
	}
	
	if(boja=='g' || boja=='G'){
		led.mux_color_or_segm=1;
	}
	
	if(boja=='b' || boja=='B'){
		led.mux_color_or_segm=2;
	}
	
	delay(100);
	while(Serial.available()>0){ 
		Serial.read();
	}
	delay(100);

	Serial.print("Unesi koordinatu x:");
	while(Serial.available()==0){}
	x=Serial.parseInt();
	Serial.println(x);
	col=x;

	while(Serial.available()>0){ 
		Serial.read();
	}

	Serial.print("Unesi koordinatu y:");
	while(Serial.available()==0){}
	y=Serial.parseInt();
	Serial.println(y);
	led.mux_row=y;

	while(Serial.available()>0){ 
		Serial.read();
	}

}
