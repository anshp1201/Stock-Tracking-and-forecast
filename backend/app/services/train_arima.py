import pandas as pd
import pickle
import os
import pmdarima as pm
import numpy as np

from sklearn.metrics import mean_squared_error
from app.services.stock_data_collection import fetch_stock_data

MODEL_FOLDER = "app/models/saved_models" #wanted to originally save in data/models but it was messing with access
os.makedirs(MODEL_FOLDER, exist_ok=True)

def train_arima(symbol):
    file_path = f"data/stock_data/{symbol}.csv"
    
    if not os.path.exists(file_path):
        #raise FileNotFoundError(f"No data found for {symbol}. Please fetch data first.")
        fetch_stock_data(symbol)
    
    df = pd.read_csv(file_path, index_col=0, parse_dates=True)
    df = df[['Close']].dropna()

    df['Close'] = np.log(df['Close'])

    # Split into train and test
    train_size = int(len(df) * 0.8)
    train, test = df[:train_size], df[train_size:]

    print(f"Training ARIMA model for {symbol}...")

    model = pm.auto_arima(
        train['Close'].values,
        start_p=0, max_p=10, #limiting these values to save on time
        start_q=0, max_q=10,
        d=None,        
        seasonal=False,
        stepwise=False, #not stationary
        n_jobs=-1,
        trace=True
                   )
    print(model.summary()) #debugging,, also shows model performance

    print(f"Best model order: {model.order}")
    
    forecast = model.predict(n_periods=len(test))
    mse = mean_squared_error(test['Close'], forecast)
    print(f"Mean Squared Error (MSE): {mse}")

    # Save model
    model_path = os.path.join(MODEL_FOLDER, f"{symbol}_arima.pkl")
    with open(model_path, "wb") as model_file:
        pickle.dump(model, model_file)
    print(f"Model saved to {model_path}")

    return model_path