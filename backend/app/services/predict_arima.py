import pickle
import numpy as np
import os

from app.services.train_arima import train_arima

def predict_stock(symbol, steps):
    model_path = f"app/models/saved_models/{symbol}_arima.pkl"

    if not os.path.exists(model_path):
        print(f"No model found for {symbol}. Training new ARIMA model...")
        train_arima(symbol)

    with open(model_path, "rb") as f:
        model = pickle.load(f)

    print(f"Model loaded: {model}")
    
    # Generate the predictions in log scale
    forecast_log = model.predict(n_periods=steps)
    
    # Reverse the log transformation - recommended for stock prices (? not too sure but works and gets good eval)
    predictions = np.exp(forecast_log)  # Convert from log scale to original scale
    
    print(f"Predictions: {predictions}")
    
    return predictions.tolist()