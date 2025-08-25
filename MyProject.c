
signed char count;
char left, right;
int i;
int step = 1;
char portc_value[] = {
    0b00010001, // red(west) + yellow(south)
    0b00100001, // red(west) + green(south)
    0b00001010, // red(south) + yellow(west)
    0b00001100  // red(south) + green(west)
};

void _counter(signed char count) {
    left = count / 10;
    right = count % 10;

    porta = right;
    portd.b1 = 0;
    portd.b2 = 1;
    delay_ms(10);

    porta = left;
    portd.b1 = 1;
    portd.b2 = 0;
    delay_ms(10);
}
int state;int startCount, endCount;
void main() {
    trisb = 0b00000011;  // RB0=manual, RB1=step as inputs
    trisa = 0;
    trisc = 0;
    trisd = 0;

    porta = 0;
    portc = 0;
    portd.b1 = 0;
    portd.b2 = 0;

    state = 0;

    while(1) {
        if (PORTB.B0 == 0) {
            portc = portc_value[state];
            if(state == 0) { startCount = 15; endCount = 13; }
            else if(state == 1) { startCount = 13; endCount = 0; }
            else if(state == 2) { startCount = 23; endCount = 20; }
            else { startCount = 20; endCount = 0; }

            for(count = startCount; count >= endCount; count--) {
                for(i=0; i<50; i++) {
                    _counter(count);
                    if(PORTB.B0 == 1) break;
                }
                if(PORTB.B0 == 1) break;
            }

            state++;
            if(state > 3) state = 0;
        }
        else {

           if(PORTB.B1 == 1) {
        while(PORTB.B1 == 1);
        state++;
        if(state > 3) state = 0;
         }
         portc = portc_value[state];


           }
        }
    }