#include "../../ctp2_code/ui/netshell/ChimeraDiplomacy.h"
#include <stdio.h>

int main()
{
	ChimeraDiplomacy context;
	context.SetTurnSerial(10);
	context.Remember(1, 3, 42);
	context.SetPacketSerial(10);
	if (!context.Accept(1, 3, 42)) return 1;
	context.SetTurnSerial(13); // Other civilizations played while the reply was in flight.
	if (!context.Accept(1, 3, 42)) return 2;
	context.Remember(1, 3, 43); // A different proposal must not inherit that old reply.
	if (context.Accept(1, 3, 43)) return 3;
	context.SetPacketSerial(13);
	if (!context.Accept(1, 3, 43)) return 4;
	context.SetPacketSerial(14);
	if (context.Accept(1, 3, 43)) return 5;
	context.SetPacketSerial(0);
	if (context.Accept(1, 3, 43)) return 6;
	context.SetPacketSerial(10);
	if (context.Accept(3, 1, 42) || context.Accept(1, 3, -1) || context.Accept(1, 1, 42)) return 7;
	context.Reset();
	context.SetTurnSerial(20);
	context.SetPacketSerial(20);
	if (!context.Accept(1, 3, 90)) return 8; // Existing save: preserve current-generation handling.
	context.SetPacketSerial(19);
	if (context.Accept(1, 3, 90)) return 9;
	context.Reset();
	context.SetTurnSerial(0xfffffffeU);
	context.Remember(1, 3, 99);
	context.SetTurnSerial(2);
	context.SetPacketSerial(0xffffffffU);
	if (!context.Accept(1, 3, 99)) return 10;
	context.Remember(1, 3, 100);
	if (context.Accept(1, 3, 100)) return 11;
	puts("PASS: pending proposal, delayed reply, replacement, future/zero serial, reset, wraparound");
	return 0;
}
