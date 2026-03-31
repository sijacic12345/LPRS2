#include "common.hpp"

void generate_food(u8 food_row,u8 food_col){
	food_row=random(0,8);
	food_col=random(0,8);
}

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

	Serial.println("Unesi boju:");
}

u8 direction_up=0;
u8 direction_down=0;
u8 direction_right=1;
u8 direction_left=0;

char boja;


void loop() {
	delay(1000/25); // [ms]

	static u8 scan_col = 0;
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

	if(Serial.available()>0){
		boja=Serial.read();
		Serial.println(boja);
	}

	if(boja=='r' || boja=='R'){
		led.mux_color_or_segm=0;
	}

	if(boja=='g' || boja=='G'){
		led.mux_color_or_segm=1;
	}

	if(boja=='b' || boja=='B'){
		led.mux_color_or_segm=2;
	}
	

	if(pb.up==1){
		direction_up=1;
		direction_down=0;
		direction_left=0;
		direction_right=0;
	}

	if(pb.down==1){
		direction_up=0;
		direction_down=1;
		direction_left=0;
		direction_right=0;
	}

	if(pb.left==1){
		direction_up=0;
		direction_down=0;
		direction_left=1;
		direction_right=0;
	}

	if(pb.right==1){
		direction_up=0;
		direction_down=0;
		direction_left=0;
		direction_right=1;
	}

	
	if(direction_right==1){
		col++;
		delay(150);
		if(col==8){
			col=0;
		}
	}

	if(direction_left==1){
		if(col==0){
			col=8;
		}
		col--;
		delay(150);
	}

	if(direction_down==1){
		led.mux_row++;
		delay(150);
		if(led.mux_row==7){
			led.mux_row=0;
		}
	}

	if(direction_up==1){
		led.mux_row--;
		delay(150);
		if(led.mux_row==0){
			led.mux_row=7;
		}
	}
	
}
	
	/*col++;
	if(col == 8){
		col = 0;
		
		led.mux_row++;
		if(led.mux_row == 0){
			led.mux_color_or_segm++;
		}
		
		DEBUG(pb.up);
		DEBUG(pb.down);
		DEBUG(pb.left);
		DEBUG(pb.right);
		Serial.println();
	}*/
	
