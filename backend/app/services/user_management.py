from werkzeug.security import generate_password_hash, check_password_hash

from app.models.database import db
from app.models.user import User
from app.models.tracked_stock import TrackedStock

def register_user(username, password):
   hash_pass = generate_password_hash(password)
   user = User(username=username, password=hash_pass)
   db.session.add(user)
   db.session.commit()
   return {"message": "User registered"}

def login_user(username, password):
    user = User.query.filter_by(username=username).first()
    if user and check_password_hash(user.password, password):
        return {"message": "Login successful"}
    else:
        return {"error": "Invalid credentials"}

def track_stock(username, symbol):
  user = User.query.filter_by(username=username).first()
  stock = TrackedStock(user_id=user.id, symbol=symbol)
  db.session.add(stock)
  db.session.commit()
  return {"message": f"Tracking {symbol} for {username}"}

def get_tracked_stocks(username):
   user = User.query.filter_by(username=username).first()
   if not user:
      return []
   return [s.symbol for s in user.tracked_stocks]