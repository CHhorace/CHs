#ifndef FRACTION_H
#define FRACTION_H

/*
 * fraction.h
 * A simple, header-only rational number library.
 * June 27th 2026
 */
#include<iostream>
#include<stdexcept>
#include<cmath>
#include<algorithm>
namespace detail{
inline int GCD(int sa,int sb){
	int a=std::abs(std::max(sa,sb));
	int b=std::abs(std::min(sa,sb));
	while(b){
		int c=a%b;
		a=b;
		b=c;
	}
	return a;
}
}
namespace math{
class fraction{
	public:
	int numerator;
	int denominator;
	fraction(int a,int b):numerator(a),denominator(b){
		if(denominator==0){
			throw std::runtime_error("分母不能为0");
		}
		simplify();
	}
	void simplify(){
    	int n=detail::GCD(numerator,denominator);
    	numerator/=n;
    	denominator/=n;
    	if(denominator<0){
        	denominator=-denominator;
        	numerator=-numerator;
	    }
	}
	double decimal()const{
    	return numerator/(double)denominator;
	}
	fraction& operator+=(const fraction& rhs);
	fraction& operator-=(const fraction& rhs);
	fraction& operator*=(const fraction& rhs);
	fraction& operator/=(const fraction& rhs);
    fraction& operator++();
    fraction operator++(int);
	~fraction()=default;
};
inline fraction operator+(const fraction& lhs, const fraction& rhs) {
    int n=lhs.numerator*rhs.denominator+rhs.numerator*lhs.denominator;
    int d=lhs.denominator*rhs.denominator;
    return fraction(n,d);
}
inline fraction operator-(const fraction& lhs, const fraction& rhs) {
    int n=lhs.numerator*rhs.denominator-rhs.numerator*lhs.denominator;
    int d=lhs.denominator*rhs.denominator;
    return fraction(n,d);
}
inline fraction operator*(const fraction& lhs, const fraction& rhs) {
    int n=lhs.numerator*rhs.numerator;
    int d=lhs.denominator*rhs.denominator;
    return fraction(n,d);
}
inline fraction operator/(const fraction& lhs, const fraction& rhs) {
	if(rhs.numerator==0)throw std::runtime_error("division by zero fraction");
    int n=lhs.numerator*rhs.denominator;
    int d=lhs.denominator*rhs.numerator;
    return fraction(n,d);
}
inline fraction& fraction::operator+=(const fraction& rhs) {
    numerator=numerator*rhs.denominator+rhs.numerator*denominator;
    denominator*=rhs.denominator;
    simplify();
    return *this;
}
inline fraction& fraction::operator-=(const fraction& rhs) {
    numerator=numerator*rhs.denominator-rhs.numerator*denominator;
    denominator*=rhs.denominator;
    simplify();
    return *this;
}
inline fraction& fraction::operator*=(const fraction& rhs) {
    numerator*=rhs.numerator;
    denominator*=rhs.denominator;
    simplify();
    return *this;
}
inline fraction& fraction::operator/=(const fraction& rhs) {
	if(rhs.numerator==0)throw std::runtime_error("division by zero fraction");
    numerator*=rhs.denominator;
    denominator*=rhs.numerator;
    simplify();
    return *this;
}
inline fraction& fraction::operator++(){
    numerator+=denominator;
    simplify();
    return *this;
}
inline fraction fraction::operator++(int){
    fraction old=*this;
    ++(*this);
    return old;
}
inline bool operator==(const fraction& a,const fraction& b){
    return a.numerator==b.numerator&&a.denominator==b.denominator;
}
inline bool operator<(const fraction& a,const fraction& b){
    return a.numerator*b.denominator<b.numerator*a.denominator;
}
inline bool operator>(const fraction& a,const fraction& b){
    return a.numerator*b.denominator>b.numerator*a.denominator;
}
inline bool operator<=(const fraction& a,const fraction& b){
    return !(a.numerator*b.denominator>b.numerator*a.denominator);
}
inline bool operator>=(const fraction& a,const fraction& b){
    return !(a.numerator*b.denominator<b.numerator*a.denominator);
}
inline std::ostream& operator<<(std::ostream& os,const fraction& f){
    os<<f.numerator;
    if(f.denominator!=1)os<<'/'<<f.denominator;
    return os;
}
}
#endif