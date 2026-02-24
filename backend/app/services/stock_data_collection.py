import os
import requests
import pandas as pd
import json

from dotenv import load_dotenv
from datetime import datetime, timedelta

load_dotenv()


ALPHA_VANTAGE_API_KEY = os.getenv("ALPHA_VANTAGE_API_KEY")

DATA_FOLDER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../..", "data", "stock_data") #Store stock data
CACHE_FOLDER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../..","data", "stock_info_cache") #Store stock info

os.makedirs(CACHE_FOLDER, exist_ok=True)
os.makedirs(DATA_FOLDER, exist_ok=True)

CACHE_EXPIRY_HOURS = 24

#Stock info cache functions #############################

def get_cache_path(symbol):
    return os.path.join(CACHE_FOLDER, f"{symbol.upper()}_info.json")

def is_cache_valid(file_path):
    if not os.path.exists(file_path):
        return False
    modified_time = datetime.fromtimestamp(os.path.getmtime(file_path))
    return datetime.now() - modified_time < timedelta(hours=CACHE_EXPIRY_HOURS)

def fetch_stock_info(symbol):

    cache_file = get_cache_path(symbol)

    # Check cache
    if is_cache_valid(cache_file):
        with open(cache_file, "r") as f:
            cached_data = json.load(f)
        return cached_data

    if not ALPHA_VANTAGE_API_KEY:
        raise ValueError("Missing Alpha Vantage API Key.")

    url = "https://www.alphavantage.co/query"
    params = {
        "function": "OVERVIEW",
        "symbol": symbol,
        "apikey": ALPHA_VANTAGE_API_KEY
    }

    try:
        response = requests.get(url, params=params)
        response.raise_for_status()
        data = response.json()

        if not data or "Name" not in data:
            print(f"Error fetching overview for {symbol}: {data.get('Note', 'Unknown error')}")
            return None

        selected_fields = {
            "Symbol": data.get("Symbol"),
            "Name": data.get("Name"),
            "Description": data.get("Description"),
            "Sector": data.get("Sector"),
            "Industry": data.get("Industry"),
            "MarketCapitalization": data.get("MarketCapitalization"),
            "PERatio": data.get("PERatio"),
            "EPS": data.get("EPS"),
            "DividendYield": data.get("DividendYield"),
            "52WeekHigh": data.get("52WeekHigh"),
            "52WeekLow": data.get("52WeekLow")
        }

        # Save to cache
        with open(cache_file, "w") as f:
            json.dump(selected_fields, f)

        return selected_fields

    except requests.RequestException as e:
        print(f"Request error: {e}")
        return None


#Stock Data function ###########################################

def fetch_stock_data(symbol, outputsize="full"):

    if not ALPHA_VANTAGE_API_KEY:
        raise ValueError("Alpha Vantage API key is missing. Ensure it's set in the .env file.")

    url = "https://www.alphavantage.co/query"
    params = {
        "function": "TIME_SERIES_DAILY",
        "symbol": symbol,
        "apikey": ALPHA_VANTAGE_API_KEY,
        "outputsize": outputsize,
        "datatype": "json"
    }

    # API Request
    try:
        response = requests.get(url, params=params)
        response.raise_for_status()  # Raise error for bad responses (4xx, 5xx)
        data = response.json()
    except requests.RequestException as e:
        print(f"Request failed: {e}")
        return None

    # Validate Data
    if "Time Series (Daily)" not in data:
        print(f"Error fetching data for {symbol}: {data.get('Note', 'Unknown error')}")
        return None

    # Process Data
    df = pd.DataFrame.from_dict(data["Time Series (Daily)"], orient="index")
    df = df.rename(columns={
        "1. open": "Open",
        "2. high": "High",
        "3. low": "Low",
        "4. close": "Close",
        "5. volume": "Volume"
    })
    df.index = pd.to_datetime(df.index)
    df = df.sort_index()
    df = df.astype(float)  # Ensure numeric data types

    # Filter to last 10 years
    ten_years_ago = datetime.now() - timedelta(days=10*365)
    df_filtered = df[df.index >= ten_years_ago]

    # Save the filtered data to CSV
    file_path = os.path.join(DATA_FOLDER, f"{symbol}.csv")
    df_filtered.to_csv(file_path)
    print(f"Data for the past 10 years saved to {file_path}")

    return file_path


def get_stock_data_by_range(symbol, range_str):
    file_path = os.path.join("data", "stock_data", f"{symbol}.csv")
    if not os.path.exists(file_path):
        fetch_stock_data(symbol)
        #return {"error": f"No data for {symbol}"}
    
    df = pd.read_csv(file_path, index_col=0, parse_dates=True)
    today = datetime.now()

    days_map = {
        "1w": 7,
        "1m": 30,
        "3m": 90,
        "6m": 180,
        "1y": 365,
        "3y": 1095
    }

    days = days_map.get(range_str, 365)
    start_date = today - timedelta(days=days)
    filtered = df[df.index >= start_date]

    # Convert the dates and prices to lists for the frontend
    dates = filtered.index.strftime('%Y-%m-%d').tolist()  
    prices = filtered['Close'].tolist()  # Assuming 'Close' is the column with stock prices

    print(f"Filtered data:\n{filtered.head()}")

    return {"dates": dates, "prices": prices}

def get_last_known_price(symbol):
    # Get the last known stock price (without transformation)
    df = pd.read_csv(f"data/stock_data/{symbol}.csv", index_col=0, parse_dates=True)
    last_price = df['Close'].iloc[-1]  # Get the last close price
    return last_price
