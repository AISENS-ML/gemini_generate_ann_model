
# ANN Model Training and C Deployment Demo

This project is a demonstration of a complete Machine Learning workflow, from training a model in Python to deploying it for inference in C. This project was generated with the help of the Gemini Code Assist.

## Demo Prompt

To recreate this project, you can use the following prompt with Gemini Code Assist:

```
Hi Gemini, I'm creating a demo video for aspiring ML engineers. I'd like your help to build a complete project from scratch.

I have a dataset in the current directory for a binary classification problem, with data available in both CSV and C header file formats.

Here's what I'd like you to do:

1.  **Build an Artificial Neural Network (ANN) model in Python.** This Python script should:
    *   Load and preprocess the data from the `.csv` files.
    *   Train the ANN model.
    *   Evaluate the model's performance on the test set.
    *   **Crucially, export the trained model's weights, biases, and any scaling parameters to a C header file named `model.h`.**

2.  **Create a C program (`main.c`)** that performs inference using the generated `model.h`. This program should:
    *   Load the test data from the provided `.h` files.
    *   Implement the forward pass of the neural network to make predictions.
    *   Calculate and print the accuracy of the C model on the test set, so we can compare it with the Python model's accuracy.

3.  **Provide a `Makefile`** to automate the entire process: training the Python model, generating the C header, compiling the C code, and running the final executable.

Essentially, I want to demonstrate a full workflow: training a model in a high-level framework like Python/TensorFlow and then deploying it in a low-level language like C for efficient inference. Can you help me with this?
```

## Usage

To run this project, you will need to have Python3, pip, and gcc installed. You will also need to set up a virtual environment with the necessary Python packages.

1. **Activate your virtual environment:**
   ```bash
   source /path/to/your/virtualenv/bin/activate
   ```

2.  **Build the project:**
    ```bash
    make
    ```
    This command will run the Python script to train the model and generate the `model.h` file, and then compile the C code.

3.  **Run the C model for inference:**
    ```bash
    make run
    ```
    This will execute the compiled C program and print the accuracy of both the Python and C models.

4.  **Clean up:**
    ```bash
    make clean
    ```
    This will remove all generated files.
