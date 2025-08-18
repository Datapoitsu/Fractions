#include <iostream>
#include <iomanip>
#include <iostream>
#include <math.h>
#include <string>

int GreatestCommonDivisor(int a, int b)
{
    if(b == 0)
    {
        return a;
    }
    else
    {
        return(GreatestCommonDivisor(b,(a % b)));
    }
}

int LeastCommonMultiple(int a, int b)
{
    return(a * b / GreatestCommonDivisor(a,b));
}

struct Fraction
{
    //Both the numerator and denominator must be integers all the time.
    int numerator;
    int denominator;
    Fraction (int n, int d)
    {
        numerator = n;
        denominator = d;
    }
    Fraction (int n)
    {
        numerator = n;
        denominator = 1;
    }

    static Fraction Reciprocal(Fraction f)
    {
        return {f.denominator,f.numerator};
    }

    static void SimplifyFraction(Fraction *f)
    {
        if(f->numerator == 0)
        {
            // (0/1) = (0/X)
            f->denominator = 1;
            return;
        }
        if(f->numerator == f->denominator) // x/x = 1/1
        {
            f->numerator = 1;
            f->denominator = 1;
            return;
        }
        if(abs(f->numerator) == 1 or abs(f->denominator) == 1)
        {
            //Can't have smaller numerator or denominator than one (or minus one).
            return;
        }
        if(f->denominator == 0)
        {
            std::cout << "\x1b[38;2;255;0;0mError: denominator can't be zero at SimplifyFraction(" << *f << ")\x1b[0m" << std::endl;
        }
        int gcd = GreatestCommonDivisor(abs(f->numerator),abs(f->denominator));
        f->numerator = (f->numerator / gcd);
        f->denominator = (f->denominator / gcd);
    }

    static void ReduceFraction(Fraction *f)
    {
        SimplifyFraction(f);
    }

    static void ExpandFraction(Fraction *f, int newDenominator)
    {
        int multiplier = newDenominator / f->denominator;
        f->numerator = f->numerator * multiplier;
        f->denominator = newDenominator;
    }

    static void EquivalentFractions(Fraction *f1, Fraction *f2)
    {
        if(f1->denominator == f2->denominator)
        {
            return;
        }
        if(f1->denominator == 0)
        {
            std::cout << "\x1b[38;2;255;0;0mError: denominator can't be zero at EquivalentFractions(" << *f1 << ")\x1b[0m" << std::endl;
            return;
        }
        if(f2->denominator == 0)
        {
            std::cout << "\x1b[38;2;255;0;0mError: denominator can't be zero at EquivalentFractions(" << *f2 << ")\x1b[0m" << std::endl;
            return;
        }
        //Simplifying first to avoid huge numbers.
        SimplifyFraction(f1);        
        SimplifyFraction(f2);
        int lcm = LeastCommonMultiple(f1->denominator,f2->denominator);
        ExpandFraction(f1,lcm);
        ExpandFraction(f2,lcm);
    }

    static Fraction* FloatToFraction(float f)
    {
        if(f == 0)
        {
            Fraction *f1 = new Fraction(0);
            return f1;
        }
        std::string s = std::to_string(f);
        int denominatorSize = s.length() - s.find('.') - 1;
        std::string sub = s.substr(s.find('.') + 1,denominatorSize);
        //                                              integer part              decimal             sign              denominator    
        Fraction *f1 = new Fraction(((pow(10,denominatorSize) * abs((int)f)) + (std::stoi(sub))) * (f / abs(f)), pow(10,denominatorSize));
        Fraction::SimplifyFraction(f1);
        return f1;
    }

    // -------------------- Overriding operators -------------------- //

    // ----- plus ----- //
    Fraction& operator+=(const Fraction& other)
    {
        Fraction *fractionHolder = new Fraction(other.numerator,other.denominator);
        EquivalentFractions(this,fractionHolder);
        numerator += fractionHolder->numerator;
        SimplifyFraction(this);
        return *this;
    }

    friend Fraction operator+(Fraction f1, const Fraction& f2)
    {
        return f1 += f2;
    }

    // ----- Minus ----- //
    Fraction operator-=(const Fraction& other)
    {
        Fraction *fractionHolder = new Fraction(other.numerator,other.denominator);
        EquivalentFractions(this,fractionHolder);
        numerator -= fractionHolder->numerator;
        SimplifyFraction(this);
        return *this;
    }

    friend Fraction operator-(Fraction f1, const Fraction& f2)
    {
        return f1 -= f2;
    }
    
    // ----- Multiplication ----- //
    Fraction operator*=(const Fraction& other)
    {
        numerator *= other.numerator;
        denominator *= other.denominator;
        SimplifyFraction(this);
        return *this;
    }

    friend Fraction operator*(Fraction f1, const Fraction& f2)
    {
        return f1 *= f2;
    }

    // ----- Division ----- //
    Fraction operator/=(const Fraction& other)
    {
        *this *= Fraction::Reciprocal(other);
        SimplifyFraction(this);
        return *this;
    }
    
    friend Fraction operator/(Fraction f1, const Fraction& f2)
    {
        return f1 /= f2;
    }

    static void PrintMixedFraction(Fraction *f)
    {
        SimplifyFraction(f);
        int integerPart = (int)(f->numerator / f->denominator);
        int numeratorPart = f->numerator % f->denominator;
        if(integerPart > 0)
        {
            std::cout << integerPart;
        }
        if(numeratorPart == 0)
        {
            std::cout << std::endl;
            return;
        }
        if(integerPart > 0 && numeratorPart != 0)
        {
            std::cout << " & ";
        }
        std::cout << "(" << numeratorPart << "/" << f->denominator << ")" << std::endl;
    }

    static float Decimal(Fraction *f)
    {
        SimplifyFraction(f);
        return f->numerator / f->denominator;
    }

    // ---------- Boolean operators ---------- //

    // ----- Equal ----- //
    bool operator==(const Fraction& other) const{
        Fraction *f1 = new Fraction(numerator, denominator);
        Fraction *f2 = new Fraction(other.numerator, other.denominator);
        EquivalentFractions(f1,f2);
        return f1->numerator == f2->numerator;
    }

    // ----- Greater ----- //
    bool operator>(const Fraction& other) const{
        Fraction *f1 = new Fraction(numerator, denominator);
        Fraction *f2 = new Fraction(other.numerator, other.denominator);
        EquivalentFractions(f1,f2);
        return f1->numerator > f2->numerator;
    }

    // ----- Lesser ----- //
    bool operator<(const Fraction& other) const{
        Fraction *f1 = new Fraction(numerator, denominator);
        Fraction *f2 = new Fraction(other.numerator, other.denominator);
        EquivalentFractions(f1,f2);
        return f1->numerator < f2->numerator;
    }

    // ----- Greater or equal ----- //
    bool operator>=(const Fraction& other) const{
        Fraction *f1 = new Fraction(numerator, denominator);
        Fraction *f2 = new Fraction(other.numerator, other.denominator);
        EquivalentFractions(f1,f2);
        return f1->numerator > f2->numerator || f1->numerator == f2->numerator;
    }

    // ----- Lesser or equal ----- //
    bool operator<=(const Fraction& other) const{
        Fraction *f1 = new Fraction(numerator, denominator);
        Fraction *f2 = new Fraction(other.numerator, other.denominator);
        EquivalentFractions(f1,f2);
        return f1->numerator < f2->numerator || f1->numerator == f2->numerator;
    }

    // ----- Unequal ----- //
    bool operator!=(const Fraction& other) const{
        Fraction *f1 = new Fraction(numerator, denominator);
        Fraction *f2 = new Fraction(other.numerator, other.denominator);
        EquivalentFractions(f1,f2);
        return f1->numerator != f2->numerator;
    }

    // ----- Printing ----- //
    friend std::ostream& operator<<(std::ostream& os, const Fraction& pt); //overriding << operator
};

std::ostream& operator<<(std::ostream& os, const Fraction& f1) // overriding << operator
{
    os << f1.numerator << "/" << f1.denominator;
    return os;
}

void TestReduction()
{
    Fraction *f1 = new Fraction(12,8);
    Fraction::ReduceFraction(f1); // -> 3/2
    std::cout << *f1 << std::endl;
    
    f1 = new Fraction(8,12);
    Fraction::ReduceFraction(f1); // -> 2/3
    std::cout << *f1 << std::endl;
    
    f1 = new Fraction(0,50);
    Fraction::ReduceFraction(f1); // -> 0/1
    std::cout << *f1 << std::endl;

    f1 = new Fraction(50,0);
    Fraction::ReduceFraction(f1); // -> ERROR
    std::cout << *f1 << std::endl;

    f1 = new Fraction(12,12);
    Fraction::ReduceFraction(f1); // -> 1/1
    std::cout << *f1 << std::endl;

    f1 = new Fraction(-12,12);
    Fraction::ReduceFraction(f1); // -> -1/1
    std::cout << *f1 << std::endl;

    f1 = new Fraction(36,-12);
    Fraction::ReduceFraction(f1); // -> 3/-1
    std::cout << *f1 << std::endl;
}

void TestEquivelancy()
{
    Fraction *f1 = new Fraction(5,6);
    Fraction *f2 = new Fraction(2,4);
    std::cout << *f1 << " | " << *f2 << std::endl;
    Fraction::EquivalentFractions(f1,f2);
    std::cout << *f1 << " | " << *f2 << std::endl;

    Fraction *f3 = new Fraction(-5,6);
    Fraction *f4 = new Fraction(-2,4);
    std::cout << *f3 << " | " << *f4 << std::endl;
    Fraction::EquivalentFractions(f3,f4);
    std::cout << *f3 << " | " << *f4 << std::endl;
    
}

void TestPlusMinus()
{
    Fraction *f1 = new Fraction(5,6);
    Fraction *f2 = new Fraction(2,4);
    Fraction *f3 = new Fraction(17,12);
    std::cout << *f1 << std::endl;
    *f1 += *f2;
    std::cout << *f1 << std::endl;
    *f1 -= *f3;
    std::cout << *f1 << std::endl;
    std::cout << *f1 + *f2 << std::endl;
}

void TestMultiply()
{
    Fraction *f1 = new Fraction(4,6);
    Fraction *f2 = new Fraction(2,4);
    std::cout << *f1 << "|" << *f2 << std::endl;
    *f1 *= *f2;
    std::cout << *f1 << std::endl;
}

void TestDivide()
{
    Fraction *f1 = new Fraction(1,4);
    Fraction *f2 = new Fraction(5,6);
    std::cout << *f1 << "|" << *f2 << std::endl;
    *f1 /= *f2;
}

void GeneralTest() //Shows the failure of floating point numbers :)
{
    float f1,f2;
    f1 = 0.1;
    f2 = 0.2;
    std::cout << std::setprecision(17) << f1 + f2 << std::endl;

    Fraction *fa1, *fa2;
    fa1 = new Fraction(1,10);
    fa2 = new Fraction(2,10);

    std::cout << *fa1 + *fa2 << std::endl;
}

void TestFloatToFrac()
{
    Fraction *f1 = Fraction::FloatToFraction(1.234568f);
    Fraction *f2 = Fraction::FloatToFraction(-1.234568f);
    Fraction *f3 = Fraction::FloatToFraction(0.0f);
    std::cout << *f1 << std::endl;
    std::cout << *f2 << std::endl;
    std::cout << *f3 << std::endl;
}

void TestBooalean()
{
    Fraction *f1 = new Fraction(2,3);
    Fraction *f2 = new Fraction(2,3);

    std::cout << (*f1 == *f2) << std::endl;
    std::cout << (*f1 > *f2) << std::endl;
    std::cout << (*f1 < *f2) << std::endl;
    std::cout << (*f1 >= *f2) << std::endl;
    std::cout << (*f1 <= *f2) << std::endl;
    std::cout << (*f1 != *f2) << std::endl;
}

int main(int argc, char *argv[])
{
    TestBooalean();
    return 1;
}