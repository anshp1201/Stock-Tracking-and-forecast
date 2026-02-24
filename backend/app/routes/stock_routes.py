from flask import Blueprint, request, jsonify


from app.services.stock_data_collection import fetch_stock_data, fetch_stock_info, get_stock_data_by_range
from app.services.train_arima import train_arima
from app.services.predict_arima import predict_stock
from app.services.evaluate import evaluate_model

stock_bp = Blueprint('stock', __name__)


@stock_bp.route('/stock_info', methods=['GET'])
def stock_info():
    symbol = request.args.get('symbol')
    if not symbol:
        return jsonify({"error": "Missing symbol parameter"}), 400

    info = fetch_stock_info(symbol)
    if info is None:
        return jsonify({"error": f"Could not fetch info for {symbol}"}), 500

    return jsonify(info)

@stock_bp.route("/chart", methods=["GET"])
def chart():
    symbol = request.args.get("symbol")
    range_str = request.args.get("range")  # '1w', '1m', '3m', etc.
    data = get_stock_data_by_range(symbol, range_str)

    #data_str_keys = {str(k): v for k, v in data.items()}

    return jsonify(data)

@stock_bp.route("/collect", methods=["GET"])
def collect():
  symbol = request.args.get("symbol")
  file_path = fetch_stock_data(symbol)
  return jsonify({"message": f"Data collected for {symbol}", "file": file_path})

@stock_bp.route("/train", methods=["POST"])
def train():
  data = request.json
  symbol = data["symbol"]
  model_path = train_arima(symbol)
  return jsonify({"message": f"Model trained and saved at {model_path}"})

@stock_bp.route("/predict", methods=["GET"])
def predict():
    symbol = request.args.get("symbol")
    steps = int(request.args.get("steps"))
    
    # Call the predict_stock function and get the predictions as a list
    predictions = predict_stock(symbol, steps)
    
    # Return the response as JSON
    return jsonify({"symbol": symbol, "predictions": predictions})

@stock_bp.route("/evaluate", methods=["GET"])
def evaluate():
  symbol = request.args.get("symbol")
  result = evaluate_model(symbol)
  return jsonify(result)