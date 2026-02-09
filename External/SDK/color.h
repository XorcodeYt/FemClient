#pragma once
#include <Windows.h>
#include <iostream>


struct FLinearColor
{
	float R, G, B, A;
	FLinearColor() : R(0), G(0), B(0), A(0) {}
	FLinearColor(float r, float g, float b, float a) : R(r), G(g), B(b), A(a) {}
	FLinearColor(float r, float g, float b) : R(r), G(g), B(b), A(1.f) {}
};

struct FColor
{
    uint8_t R;
    uint8_t G;
    uint8_t B;
    uint8_t A;

    FColor() : R(0), G(0), B(0), A(255) {} // default white
    FColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255)
        : R(r), G(g), B(b), A(a) {
    }
};