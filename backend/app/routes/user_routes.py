from flask import Blueprint, request, jsonify, session
#from services.user_management import register_user, login_user, track_stock, get_tracked_stocks
from app.services.user_management import register_user, login_user, track_stock, get_tracked_stocks


user_bp = Blueprint('user', __name__)


@user_bp.route("/register", methods=["POST"])
def register():
  data = request.json
  return jsonify(register_user(data["username"], data["password"]))

@user_bp.route("/login", methods=["POST"])
def login():
  data = request.json
  result = login_user(data["username"], data["password"])
  if "error" not in result:
    session["username"] = data["username"]
  return jsonify(login_user(data["username"], data["password"]))

@user_bp.route("/logout", methods=["POST"])
def logout():
    session.pop("username", None)
    return jsonify({"message": "Logged out."})

@user_bp.route("/track", methods=["POST"])
def track():
    data = request.json
    track_stock(data["username"], data["symbol"])
    return jsonify({"message": "Stock tracked successfully."})

@user_bp.route("/tracked", methods=["GET"])
def tracked():
    username = session.get("username") or request.args.get("username")
    if not username:
        return jsonify({"error": "Unauthorized"}), 401
    return jsonify(get_tracked_stocks(username))