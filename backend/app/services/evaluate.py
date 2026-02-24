import pandas as pd
from sklearn.metrics import mean_squared_error
import pickle
import numpy as np


def evaluate_model(symbol):
    df = pd.read_csv(f"data/stock_data/{symbol}.csv", index_col=0, parse_dates=True)
    df = df[["Close"]].dropna()

    model_path = f"app/models/saved_models/{symbol}_arima.pkl"
    with open(model_path, "rb") as f:
        model = pickle.load(f)

    # Use last N points for evaluation (matching prediction steps)
    steps = 5
    actual = df["Close"].values[-steps:]

    # Predict in log scale, convert to normal scale
    forecast_log = model.predict(n_periods=steps)
    preds = np.exp(forecast_log)

    # Evaluation metrics
    mse = mean_squared_error(actual, preds)
    rmse = np.sqrt(mse)
    mape = np.mean(np.abs((actual - preds) / actual)) * 100

    return {
        "MSE": mse,
        "RMSE": rmse,
        "MAPE": mape
    }