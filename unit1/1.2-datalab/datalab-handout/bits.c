/* 
 * CS:APP Data Lab 
 * 
 * Daniel Arant
 * 
 * bits.c - Source file with your solutions to the Lab.
 *          This is the file you will hand in to your instructor.
 *
 * WARNING: Do not include the <stdio.h> header; it confuses the dlc
 * compiler. You can still use printf for debugging without including
 * <stdio.h>, although you might get a compiler warning. In general,
 * it's not good practice to ignore compiler warnings, but in this
 * case it's OK.  
 */

#if 0
/*
 * Instructions to Students:
 *
 * STEP 1: Read the following instructions carefully.
 */

You will provide your solution to the Data Lab by
editing the collection of functions in this source file.

INTEGER CODING RULES:
 
  Replace the "return" statement in each function with one
  or more lines of C code that implements the function. Your code 
  must conform to the following style:
 
  int Funct(arg1, arg2, ...) {
      /* brief description of how your implementation works */
      int var1 = Expr1;
      ...
      int varM = ExprM;

      varJ = ExprJ;
      ...
      varN = ExprN;
      return ExprR;
  }

  Each "Expr" is an expression using ONLY the following:
  1. Integer constants 0 through 255 (0xFF), inclusive. You are
      not allowed to use big constants such as 0xffffffff.
  2. Function arguments and local variables (no global variables).
  3. Unary integer operations ! ~
  4. Binary integer operations & ^ | + << >>
    
  Some of the problems restrict the set of allowed operators even further.
  Each "Expr" may consist of multiple operators. You are not restricted to
  one operator per line.

  You are expressly forbidden to:
  1. Use any control constructs such as if, do, while, for, switch, etc.
  2. Define or use any macros.
  3. Define any additional functions in this file.
  4. Call any functions.
  5. Use any other operations, such as &&, ||, -, or ?:
  6. Use any form of casting.
  7. Use any data type other than int.  This implies that you
     cannot use arrays, structs, or unions.

 
  You may assume that your machine:
  1. Uses 2s complement, 32-bit representations of integers.
  2. Performs right shifts arithmetically.
  3. Has unpredictable behavior when shifting if the shift amount
     is less than 0 or greater than 31.


EXAMPLES OF ACCEPTABLE CODING STYLE:
  /*
   * pow2plus1 - returns 2^x + 1, where 0 <= x <= 31
   */
  int pow2plus1(int x) {
     /* exploit ability of shifts to compute powers of 2 */
     return (1 << x) + 1;
  }

  /*
   * pow2plus4 - returns 2^x + 4, where 0 <= x <= 31
   */
  int pow2plus4(int x) {
     /* exploit ability of shifts to compute powers of 2 */
     int result = (1 << x);
     result += 4;
     return result;
  }

FLOATING POINT CODING RULES

For the problems that require you to implement floating-point operations,
the coding rules are less strict.  You are allowed to use looping and
conditional control.  You are allowed to use both ints and unsigneds.
You can use arbitrary integer and unsigned constants. You can use any arithmetic,
logical, or comparison operations on int or unsigned data.

You are expressly forbidden to:
  1. Define or use any macros.
  2. Define any additional functions in this file.
  3. Call any functions.
  4. Use any form of casting.
  5. Use any data type other than int or unsigned.  This means that you
     cannot use arrays, structs, or unions.
  6. Use any floating point data types, operations, or constants.


NOTES:
  1. Use the dlc (data lab checker) compiler (described in the handout) to 
     check the legality of your solutions.
  2. Each function has a maximum number of operations (integer, logical,
     or comparison) that you are allowed to use for your implementation
     of the function.  The max operator count is checked by dlc.
     Note that assignment ('=') is not counted; you may use as many of
     these as you want without penalty.
  3. Use the btest test harness to check your functions for correctness.
  4. Use the BDD checker to formally verify your functions
  5. The maximum number of ops for each function is given in the
     header comment for each function. If there are any inconsistencies 
     between the maximum ops in the writeup and in this file, consider
     this file the authoritative source.

/*
 * STEP 2: Modify the following functions according the coding rules.
 * 
 *   IMPORTANT. TO AVOID GRADING SURPRISES:
 *   1. Use the dlc compiler to check that your solutions conform
 *      to the coding rules.
 *   2. Use the BDD checker to formally verify that your solutions produce 
 *      the correct answers.
 */


#endif
//1
/* 
 * bitXor - x^y using only ~ and & 
 *   Example: bitXor(4, 5) = 1
 *   Legal ops: ~ &
 *   Max ops: 14
 *   Rating: 1
 *   And: | 1 | 0 | Not:  | 1 | 0 |  Input Not: | 1 | 0 |  Not:  | 1 | 0 |
 *      1 | 1 | 0 |     1 | 0 | 1 |           1 | 0 | 0 |      1 | 1 | 1 |
 *      0 | 0 | 0 |     0 | 1 | 1 |           0 | 0 | 1 |      0 | 1 | 0 |
 * 
 *   Not: | 1 | 0 |
 *        | 0 | 1 |
 * 
 *   Nand: | 1 | 0 | = ~(x & y)
 *       1 | 0 | 1 |
 *       0 | 1 | 1 |
 * 
 *   Or:   | 1 | 0 | = ~(~x & ~y)
 *       1 | 1 | 1 |
 *       0 | 1 | 0 |
 * 
 *   Nor:  | 1 | 0 | = ~x & ~y
 *       1 | 0 | 0 |
 *       0 | 0 | 1 |
 * 
 *   Xor:  | 1 | 0 | 
 *       1 | 0 | 1 | 
 *       0 | 1 | 0 |
 */
int bitXor(int x, int y) {
  int nor = ~x & ~y;            
  int or = ~nor;
  int nand = ~(x & y);
  
  return or & nand;          
}
/* 
 * tmin - return minimum two's complement integer 
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 4
 *   Rating: 1
 */
int tmin(void) {
  return 1 << 31;
}
//2
/*
 * isTmax - returns 1 if x is the maximum, two's complement number,
 *     and 0 otherwise 
 *   Legal ops: ! ~ & ^ | +
 *   Max ops: 10
 *   Rating: 1
 *   Notes:
 *      max 2's complement: 0111
 *      min 2's complement: 1000
 *   
 */
int isTmax(int x) {
  int xPlus1 = x + 1; // 0111 + 1 = 1000
  int sum = xPlus1 + x; // 1000 + 0111 = 1111

  return !(sum ^ ~0) & !!(x ^ sum);
}
/* 
 * allOddBits - return 1 if all odd-numbered bits in word set to 1
 *   where bits are numbered from 0 (least significant) to 31 (most significant)
 *   Examples allOddBits(0xFFFFFFFD) = 0, allOddBits(0xAAAAAAAA) = 1
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 12
 *   Rating: 2
 */
int allOddBits(int x) {   
  int mask = 0xaa;
  int remaining;        
  mask |= 0xaa << 8;      
  mask |= 0xaa << 16;
  mask |= 0xaa << 24;
  
  remaining = x & mask;
  return !(remaining ^ mask);
}
/* 
 * negate - return -x 
 *   Example: negate(1) = -1.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 5
 *   Rating: 2
 */
int negate(int x) {
  return ~x + 1;
}
//3
/* 
 * isAsciiDigit - return 1 if 0x30 <= x <= 0x39 (ASCII codes for characters '0' to '9')
 *   Example: isAsciiDigit(0x35) = 1.
 *            isAsciiDigit(0x3a) = 0.
 *            isAsciiDigit(0x05) = 0.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 15
 *   Rating: 3
 *   Notes:
 *     0x30 = 00011110 - 30 = 00000000
 *     0x31 = 00011111 - 30 = 00000001
 *     0x32 = 00100000 - 30 = 00000010
 *     0x33 = 00100001 - 30 = 00000011
 *     0x34 = 00100010 - 30 = 00000100
 *     0x35 = 00100011 - 30 = 00000101
 *     0x36 = 00100100 - 30 = 00000110
 *     0x37 = 00100101 - 30 = 00000111
 *     0x38 = 00100110 - 30 = 00001000
 *     0x39 = 00100111 - 30 = 00001001
 * 
 *     Once you subtract 0x30, any number that has ones in the 4+ bit positions is out. And any number starting with 0x1
 *     The problem with using subtraction is that subtracting 30 from -INT_MAX results in a positive number, not a negative number, which would force branching logic
 *     0x30 = 0b00110000
 */
int isAsciiDigit(int x) {               // 0x00000000

  int zeroBased = x + (~0x30 + 1);      // 0x11100010 (-30)
  int neg1 = ~0;                        // 0x11111111
  int highBitsMask = neg1 ^ 0x7;        // 0x11111000
  int noHighBits = !(zeroBased & highBitsMask); // 0x00000001
  
  int is8 = !(zeroBased ^ 0x8);
  int is9 = !(zeroBased ^ 0x9);
    
  return noHighBits | is8 | is9;
}
/* 
 * conditional - same as x ? y : z 
 *   Example: conditional(2,4,5) = 4
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 16
 *   Rating: 3
 *     x = 1, y = 0, z = 0, r = 0
 *     x = 1, y = 1, z
 */
int conditional(int x, int y, int z) {
  int all1orAll0 = ~!!x + 1;

  return (all1orAll0 & y) | (~all1orAll0 & z);
}
/* 
 * isLessOrEqual - if x <= y  then return 1, else return 0 
 *   Example: isLessOrEqual(4,5) = 1.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 24
 *   Rating: 3
 *   Notes:
 *    0000  0000  0001  0100  0010  1110  1100  0110  0110  1000  1001  1110  0001
 *    0000  0001  0000  0010  0100  1100  1110  0110  1001  0111  0110  0001  1110
 *    0000  1111  0001  0010  1110  0010  1110  0000  1101  0001  0011  1101  0010
 *    
 *    eq    ltp   gtp   gtp   ltp   gtn   ltn   eq    gto   lto   lto   lt    gt
 *      
 */
int isLessOrEqual(int x, int y) {
  int negX = ~x + 1;
  int diff = y + negX;
  int diffIsPos = !(diff >> 31);
  int xIsNeg = x >> 31;
  int signsAreDifferent = (x ^ y) >> 31 & 1;

  return (signsAreDifferent & xIsNeg) | (!signsAreDifferent & diffIsPos);
}
//4
/* 
 * logicalNeg - implement the ! operator, using all of 
 *              the legal operators except !
 *   Examples: logicalNeg(3) = 0, logicalNeg(0) = 1
 *   Legal ops: ~ & ^ | + << >>
 *   Max ops: 12
 *   Rating: 4 
 *   Note:
 *   Cases:
 *  1. bit 31 will be different between x and -x -> return 0
 *  2. bit 31 will be zero in both (both zero) -> return 1
 *  3. bit 31 will be one in both (both INT_MIN) -> return 0
 */
int logicalNeg(int x) {
  int twosComplement = ~x + 1;          

  return ((x | twosComplement) >> 31) + 1;
}

/* howManyBits - return the minimum number of bits required to represent x in
 *             two's complement
 *  Examples: howManyBits(12) = 5 = 0b00001100 -> 0b00000101
 *            howManyBits(31) = 6 = 0b00011101 -> 0b00000110
 *            howManyBits(298) = 10
 *            howManyBits(-5) = 4 = 0b11111011 -> 0b00000100
 *            howManyBits(0)  = 1 = 0b00000000 -> 0b00000001
 *            howManyBits(-1) = 1 = 0b11111111 -> 0b00000001
 *            howManyBits(0x80000000) = 32
 *  Legal ops: ! ~ & ^ | + << >>
 *  Max ops: 90
 *  Rating: 4
 *   
 * */
int howManyBits(int x) {            // 0000 1111 0010 1000 0101
  int lastSignificantBit = 0;       
  
  int after16 = x << 16 >> 16;       
  int after8;
  int after4;
  int after2;
  int after1;
  int shift = !!(after16 ^ x) << 4; 
  lastSignificantBit += shift;
  x <<= 16 ^ shift;

  
  after8 = x << 8 >> 8;
  shift = !!(after8 ^ x) << 3;
  lastSignificantBit += shift;
  x <<= 8 ^ shift;

  after4 = x << 4 >> 4;
  shift = !!(after4 ^ x) << 2;
  lastSignificantBit += shift;
  x <<= 4 ^ shift;

  after2 = x << 2 >> 2;
  shift = !!(after2 ^ x) << 1;
  lastSignificantBit += shift;
  x <<= 2 ^ shift;
  
  after1 = x << 1 >> 1;
  shift = !!(after1 ^ x);
  lastSignificantBit += shift;
  
  return lastSignificantBit + 1;
}
//float
/* 
 * floatScale2 - Return bit-level equivalent of expression 2*f for
 *   floating point argument f.
 *   Both the argument and result are passed as unsigned int's, but
 *   they are to be interpreted as the bit-level representation of
 *   single-precision floating point values.
 *   When argument is NaN, return argument
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 4
 */
unsigned floatScale2(unsigned uf) {
  unsigned exponent = uf >> 23 & 0xFF;
  unsigned mantissa = uf & 0x007FFFFF;

  if (exponent == 0xFF && mantissa != 0) 
  {
    return uf;
  }

  if (exponent == 0)
  {
    return uf;
  }

  exponent += 1;
  exponent <<= 23;

  return (uf & 0x807FFFFF) | exponent;
}
/* 
 * floatFloat2Int - Return bit-level equivalent of expression (int) f
 *   for floating point argument f.
 *   Argument is passed as unsigned int, but
 *   it is to be interpreted as the bit-level representation of a
 *   single-precision floating point value.
 *   Anything out of range (including NaN and infinity) should return
 *   0x80000000u.
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 4
 */
int floatFloat2Int(unsigned uf) {
  return 2;
}
/* 
 * floatPower2 - Return bit-level equivalent of the expression 2.0^x
 *   (2.0 raised to the power x) for any 32-bit integer x.
 *
 *   The unsigned value that is returned should have the identical bit
 *   representation as the single-precision floating-point number 2.0^x.
 *   If the result is too small to be represented as a denorm, return
 *   0. If too large, return +INF.
 * 
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. Also if, while 
 *   Max ops: 30 
 *   Rating: 4
 */
unsigned floatPower2(int x) {
    return 2;
}
