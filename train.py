

import numpy as np
import pandas as pd
import tensorflow as tf
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler

# Load the data
train_features = pd.read_csv('train_features.csv')
train_targets = pd.read_csv('train_targets.csv')
test_features = pd.read_csv('test_features.csv')
test_targets = pd.read_csv('test_targets.csv')

# Scale the features
scaler = StandardScaler()
train_features_scaled = scaler.fit_transform(train_features)
test_features_scaled = scaler.transform(test_features)

# Build the model
model = tf.keras.models.Sequential([
    tf.keras.layers.Dense(10, activation='relu', input_shape=(train_features_scaled.shape[1],)),
    tf.keras.layers.Dense(1, activation='sigmoid')
])

model.compile(optimizer='adam',
              loss='binary_crossentropy',
              metrics=['accuracy'])

# Train the model
model.fit(train_features_scaled, train_targets, epochs=50, batch_size=32, verbose=0)

# Evaluate the model
loss, accuracy = model.evaluate(test_features_scaled, test_targets, verbose=0)
print(f'Python model accuracy: {accuracy}')

# Export the model to a C header file
with open('model.h', 'w') as f:
    f.write('#ifndef MODEL_H\n')
    f.write('#define MODEL_H\n\n')

    # Write the scaling parameters
    f.write('// Scaling parameters\n')
    f.write(f'const float mean[] = {{ {", ".join(map(str, scaler.mean_))} }};\n')
    f.write(f'const float scale[] = {{ {", ".join(map(str, scaler.scale_))} }};\n\n')

    # Write the weights and biases
    for i, layer in enumerate(model.layers):
        weights, biases = layer.get_weights()
        f.write(f'// Layer {i}\n')
        f.write(f'const float weights_{i}[{weights.shape[0]}][{weights.shape[1]}] = {{')
        for row in weights:
            f.write('{ ' + ", ".join(map(str, row)) + ' }, ')
        f.write('};\n')
        f.write(f'const float biases_{i}[{len(biases)}] = {{ {", ".join(map(str, biases))} }};\n\n')

    f.write('#endif // MODEL_H\n')

