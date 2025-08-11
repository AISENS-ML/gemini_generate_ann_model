#include <stdio.h>
#include <math.h>
#include "model.h"
#include "data_test_features.h"
#include "data_test_targets.h"

// Activation functions
float relu(float x) {
    return x > 0 ? x : 0;
}

float sigmoid(float x) {
    return 1 / (1 + exp(-x));
}

// Perform the forward pass
void predict(const float* features, float* output) {
    // Create a non-const copy of the features to be scaled
    float scaled_features[sizeof(mean) / sizeof(mean[0])];
    for (int i = 0; i < sizeof(mean) / sizeof(mean[0]); ++i) {
        scaled_features[i] = (features[i] - mean[i]) / scale[i];
    }

    // Layer 0
    float hidden_layer[sizeof(biases_0) / sizeof(biases_0[0])];
    for (int i = 0; i < sizeof(biases_0) / sizeof(biases_0[0]); ++i) {
        hidden_layer[i] = biases_0[i];
        for (int j = 0; j < sizeof(mean) / sizeof(mean[0]); ++j) {
            hidden_layer[i] += scaled_features[j] * weights_0[j][i];
        }
        hidden_layer[i] = relu(hidden_layer[i]);
    }

    // Layer 1
    float output_layer[sizeof(biases_1) / sizeof(biases_1[0])];
    for (int i = 0; i < sizeof(biases_1) / sizeof(biases_1[0]); ++i) {
        output_layer[i] = biases_1[i];
        for (int j = 0; j < sizeof(biases_0) / sizeof(biases_0[0]); ++j) {
            output_layer[i] += hidden_layer[j] * weights_1[j][i];
        }
        output[i] = sigmoid(output_layer[i]);
    }
}

int main() {
    int correct_predictions = 0;
    for (int i = 0; i < sizeof(test_features) / sizeof(test_features[0]); ++i) {
        float prediction[1];
        predict(test_features[i], prediction);
        int predicted_class = prediction[0] > 0.5 ? 1 : 0;
        if (predicted_class == test_targets[i]) {
            correct_predictions++;
        }
    }

    float accuracy = (float)correct_predictions / (sizeof(test_features) / sizeof(test_features[0]));
    printf("C model accuracy: %f\n", accuracy);

    return 0;
}
