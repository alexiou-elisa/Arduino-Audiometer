#include "Volume3.h"
#define speakerPin 9
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Max72xxPanel.h>

// Δήλωση Μεταβλητών
int answer = 0;
int frequency[6] = {125, 250, 500, 1000, 2000, 4000};
int intesity[8] = { 8, 16, 32, 64, 128, 256, 512, 1023};
int results_left[6][8];
int results_right[6][8];
int pinCS = 10;

//Δήλωση buttons
const int red_button = 4;
const int green_button = 2;

int red_buttonState;
int green_buttonState;

// Για Matrix (μεταβλητές)
int numberOfHorizontalDisplays = 4; // 4 οριζόντια matrices
int numberOfVerticalDisplays = 1;

Max72xxPanel matrix = Max72xxPanel(pinCS, numberOfHorizontalDisplays, numberOfVerticalDisplays);

//Αριστερό Αυτί (Δήλωση)
unsigned char left_ear[8] = {0}; // Δυαδικός πίνακας για κάθε στήλη του results_left

void updateLeftEar(int col) {
    for (int row = 0; row < 8; row++) {
        if (results_left[col][row] == 1) {
            left_ear[row] |= (1 << col);
        } else {
            left_ear[row] &= ~(1 << col);
        }
    }
}

//Δεξί Αυτί (Δήλωση)
unsigned char right_ear[8] = {0}; // Δυαδικός πίνακας για κάθε στήλη του results_right

void updateRightEar(int col) {
    for (int row = 0; row < 8; row++) {
        if (results_right[col][row] == 1) {
            right_ear[row] |= (1 << col);
        } else {
            right_ear[row] &= ~(1 << col);
        }
    }
}

//Σχηματισμός γραμμάτων στο matrix
void displayLetter(char letter, int matrixIndex) {
    byte L[8] = {0b01100000, 0b01100000, 0b01100000, 0b01100000, 0b01100000, 0b01100000, 0b01111110, 0b00000000};
    byte R[8] = {0b01111100, 0b01100110, 0b01100110, 0b01111100, 0b01101100, 0b01100110, 0b01100110, 0b00000000};

    for (int row = 0; row < 8; row++) {
        byte line = (letter == 'L') ? L[row] : R[row];
        for (int col = 0; col < 8; col++) {
            matrix.drawPixel(col + (matrixIndex * 8), row, (line & (1 << (7 - col))) ? HIGH : LOW);
        }
    }
}

void setup() {
    Serial.begin(9600);

    // Αρχικοπίηση buttons
    pinMode(red_button, INPUT);
    pinMode(green_button, INPUT);

    // Αρχικοποίηση Matrix
    matrix.setIntensity(3);
    matrix.fillScreen(LOW);
    matrix.write();
}

void loop() {
    // Γέμισμα πίνακα “results_left”
    Serial.println("For the LEFT EAR");
    for (int i = 0; i < 6; i++) {
        bool skipRemainingIntensities = false;

        for (int j = 0; j < 8; j++) {
            if (skipRemainingIntensities) {
                results_left[i][j] = -1;
                continue;
            }

            vol.tone(speakerPin, frequency[i], intesity[j]);
            Serial.print("Do you hear frequency ");
            Serial.print(frequency[i]);
            Serial.print(" Hz at intensity ");
            Serial.println(intesity[j]);
            Serial.println("Press Green = Yes, Red = No");

            int input = 0;
            while (!input) {
                red_buttonState = digitalRead(red_button);
                green_buttonState = digitalRead(green_button);

                if (green_buttonState == HIGH) {
                    answer = 1;
                    input = 1;
                } else if (red_buttonState == HIGH) {
                    answer = 0;
                    input = 1;
                }
            }
            results_left[i][j] = answer;

            if (answer == 1) {
                skipRemainingIntensities = true;
            }

            delay(1000);
        }
    }

    vol.tone(speakerPin, 0, 0); // Σταμάτηση του ήχου

     // Εκτύπωση των αποτελεσμάτων ως διάγραμμα
  Serial.println("Results (Frequency x Intensity):");

  // Πίνακας για να αποθηκεύσουμε αν έχει ήδη βρεθεί "1" για κάθε συχνότητα
  bool found_left[6] = {false, false, false, false, false, false};

  for (int l = 0; l < 8; l++) {
    // Εκτύπωση της τιμής έντασης
    Serial.print(intesity[l]); // Ένταση
    Serial.print("\t|");       // Διαχωριστική γραμμή για όλες τις εντάσεις

    for (int k = 0; k < 6; k++) {
      // Ελέγχουμε αν υπάρχει 1 και δεν έχει ήδη βρεθεί
      if (results_left[k][l] == 1 && !found_left[k]) {
        Serial.print("X");     // Εμφάνιση 'X' για την πρώτη τιμή 1
        found_left[k] = true;       // Σημειώνουμε ότι βρέθηκε για τη συχνότητα αυτή
      } else {
        Serial.print(" ");     // Εκτύπωση κενών για στοίχιση
      }
      Serial.print("\t");       // Διάστημα μεταξύ των στηλών
    }
    Serial.println();           // Νέα γραμμή για την επόμενη ένταση
  }

  // Εκτύπωση υπογράμμισης κάτω από τις τιμές για τις συχνότητες
  Serial.print("\t ");
  for (int k = 0; k < 6; k++) {
    Serial.print("____\t");     // Υπογράμμιση για κάθε στήλη
  }
  Serial.println();

  // Εκτύπωση των τιμών συχνότητας στο κάτω μέρος
  Serial.print("\t ");
  for (int k = 0; k < 6; k++) {
    Serial.print(frequency[k]); // Εκτύπωση της συχνότητας
    Serial.print("\t");         // Διάστημα μεταξύ των συχνοτήτων
  }
  Serial.println();

  // Γέμισμα πίνακα “results_right”
  Serial.println("For the RIGHT EAR");
    for (int i = 0; i < 6; i++) {
        bool skipRemainingIntensities = false;

        for (int j = 0; j < 8; j++) {
            if (skipRemainingIntensities) {
                results_right[i][j] = -1;
                continue;
            }

            vol.tone(speakerPin, frequency[i], intesity[j]);
            Serial.print("Do you hear frequency ");
            Serial.print(frequency[i]);
            Serial.print(" Hz at intensity ");
            Serial.println(intesity[j]);
            Serial.println("Press Green = Yes, Red = No");

            int input = 0;
            while (!input) {
                red_buttonState = digitalRead(red_button);
                green_buttonState = digitalRead(green_button);

                if (green_buttonState == HIGH) {
                    answer = 1;
                    input = 1;
                } else if (red_buttonState == HIGH) {
                    answer = 0;
                    input = 1;
                }
            }
            results_right[i][j] = answer;

            if (answer == 1) {
                skipRemainingIntensities = true;
            }

            delay(1000);
        }
    }

    vol.tone(speakerPin, 0, 0); // Σταμάτηση του ήχου

     // Εκτύπωση των αποτελεσμάτων ως διάγραμμα
  Serial.println("Results (Frequency x Intensity):");

  // Πίνακας για να αποθηκεύσουμε αν έχει ήδη βρεθεί "1" για κάθε συχνότητα
  bool found_right[6] = {false, false, false, false, false, false};

  for (int l = 0; l < 8; l++) {
    // Εκτύπωση της τιμής έντασης
    Serial.print(intesity[l]); // Ένταση
    Serial.print("\t|");       // Διαχωριστική γραμμή για όλες τις εντάσεις

    for (int k = 0; k < 6; k++) {
      // Ελέγχουμε αν υπάρχει 1 και δεν έχει ήδη βρεθεί
      if (results_right[k][l] == 1 && !found_right[k]) {
        Serial.print("X");     // Εμφάνιση 'X' για την πρώτη τιμή 1
        found_right[k] = true;       // Σημειώνουμε ότι βρέθηκε για τη συχνότητα αυτή
      } else {
        Serial.print(" ");     // Εκτύπωση κενών για στοίχιση
      }
      Serial.print("\t");       // Διάστημα μεταξύ των στηλών
    }
    Serial.println();           // Νέα γραμμή για την επόμενη ένταση
  }

  // Εκτύπωση υπογράμμισης κάτω από τις τιμές για τις συχνότητες
  Serial.print("\t ");
  for (int k = 0; k < 6; k++) {
    Serial.print("____\t");     // Υπογράμμιση για κάθε στήλη
  }
  Serial.println();

  // Εκτύπωση των τιμών συχνότητας στο κάτω μέρος
  Serial.print("\t ");
  for (int k = 0; k < 6; k++) {
    Serial.print(frequency[k]); // Εκτύπωση της συχνότητας
    Serial.print("\t");         // Διάστημα μεταξύ των συχνοτήτων
  }
  Serial.println();
  
    // Προβολή του "L" στο πρώτο matrix
    displayLetter('L', 0);

    // Προβολή του πίνακα αποτελεσμάτων στο δεύτερο matrix
    for (int col = 0; col < 6; col++) {
        updateLeftEar(col);
        for (int row = 0; row < 8; row++) {
            for (int bit = 0; bit < 8; bit++) {
                matrix.drawPixel(bit + 8, row, (left_ear[row] & (1 << bit)) ? HIGH : LOW);
            }
        }
    }

    // Προβολή του "R" στο τρίτο matrix
    displayLetter('R', 2);

    // Προβολή του πίνακα αποτελεσμάτων στο τέταρτο matrix
    for (int col = 0; col < 6; col++) {
        updateRightEar(col);
        for (int row = 0; row < 8; row++) {
            for (int bit = 0; bit < 8; bit++) {
                matrix.drawPixel(bit + 24, row, (right_ear[row] & (1 << bit)) ? HIGH : LOW);
            }
        }
    }

    matrix.write();

    while (1);
}
