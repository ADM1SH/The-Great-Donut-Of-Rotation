#include <iostream>
#include <cmath>
#include <unistd.h> // for usleep
#include <sys/ioctl.h>
#include <vector>
using namespace std;

int main() {
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    const int width = w.ws_col;
    const int height = w.ws_row;
    vector<float> z(width * height);
    vector<char> b(width * height);
    vector<int> color(width * height);

    float A = 0, B = 0;        // rotation angles
    float theta_spacing = 0.07;
    float phi_spacing = 0.02;
    float R1 = 3;              // tube radius
    float R2 = 8;              // distance from center to tube
    float K2 = 15;             // distance from viewer
    float K1 = width * K2 * 3 / (8 * (R1 + R2)) * 0.7 * 0.7 * 0.7 * 0.7; // scaling factor

    while (true) {
        // Clear arrays
        for (int i = 0; i < width * height; i++) {
            b[i] = ' ';
            z[i] = 0;
            color[i] = 0;
        }

        float cosA = cos(A), sinA = sin(A);
        float cosB = cos(B), sinB = sin(B);

        for (float theta = 0; theta < 2 * M_PI; theta += theta_spacing) {
            for (float phi = 0; phi < 2 * M_PI; phi += phi_spacing) {
                float cosTheta = cos(theta), sinTheta = sin(theta);
                float cosPhi = cos(phi), sinPhi = sin(phi);

                float circlex = R2 + R1 * cosTheta;
                float circley = R1 * sinTheta;

                float x = circlex * (cosB * cosPhi + sinA * sinB * sinPhi) - circley * cosA * sinB;
                float y = circlex * (sinB * cosPhi - sinA * cosB * sinPhi) + circley * cosA * cosB;
                float zCoord = K2 + cosA * circlex * sinPhi + circley * sinA;
                float ooz = 1 / zCoord;

                int xp = (int)(width / 2 + K1 * ooz * x);
                int yp = (int)(height / 2 - K1 * ooz * y); // negative to flip vertically

                int idx = xp + yp * width;
                                if (idx >= 0 && idx < width * height) {
                                    float L = cosPhi * cosTheta * sinB - cosA * cosTheta * sinPhi - sinA * sinTheta + cosB * (cosA * sinTheta - cosTheta * sinA * sinPhi);
                                    if (L > 0) {
                                        if (ooz > z[idx]) {
                                            z[idx] = ooz;
                                            int luminance_index = L * 8;
                                            char shades[] = ".,-~:;=!*#$@";
                                            b[idx] = shades[luminance_index > 11 ? 11 : luminance_index];
                                            
                                                                        // Glaze on top, donut on bottom
                                                                        if (circley > 0) { // Top half - Glaze
                                                                            if (luminance_index > 10) {
                                                                                color[idx] = 211; // Light pink highlight
                                                                            } else if (luminance_index > 7) {
                                                                                color[idx] = 204; // Medium pink
                                                                            } else if (luminance_index > 4) {
                                                                                color[idx] = 197; // Pink/red
                                                                            } else {
                                                                                color[idx] = 161; // Darker red
                                                                            }
                                                                        } else { // Bottom half - Donut
                                                                            if (luminance_index > 10) {
                                                                                color[idx] = 228; // Light tan highlight
                                                                            } else if (luminance_index > 7) {
                                                                                color[idx] = 179; // Medium brown
                                                                            } else if (luminance_index > 4) {
                                                                                color[idx] = 130; // Brown
                                                                            } else {
                                                                                color[idx] = 94;  // Dark brown
                                                                            }
                                                                        }                                        }
                                    }
                                }
            }
        }

        // Move cursor to top-left and print frame
        cout << "\x1b[H";
        for (int k = 0; k < width * height; k++) {
            if (color[k] != 0) {
                cout << "\x1b[38;5;" << color[k] << "m";
            }
            cout << b[k];
            if (color[k] != 0) {
                cout << "\x1b[0m";
            }
            if ((k + 1) % width == 0) cout << endl;
        }

        // Rotate
        A += 0.07;
        B += 0.03;

        usleep(20000); // 20 ms delay
    }

    return 0;
}