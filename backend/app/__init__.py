
import os
from flask import Flask
from app.models.database import db
from app.routes.user_routes import user_bp
from app.routes.stock_routes import stock_bp

def create_app():
    app = Flask(__name__)

    app.config['SECRET_KEY'] = os.environ.get("SECRET_KEY", "dev_key_change_in_production")

    app.config['SQLALCHEMY_DATABASE_URI'] = 'sqlite:///../data/database.db'
    app.config['SQLALCHEMY_TRACK_MODIFICATIONS'] = False
    db.init_app(app)

    app.register_blueprint(user_bp)
    app.register_blueprint(stock_bp)

    return app
