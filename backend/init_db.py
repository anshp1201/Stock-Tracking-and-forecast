

from app import create_app
from app.models.user import User
from app.models.tracked_stock import TrackedStock
from app.models.database import db

# Create app instance
app = create_app()

# Initialize database and create tables
with app.app_context():
    db.create_all()
    print("Database tables created successfully.")
