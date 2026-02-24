from app.models.database import db

class TrackedStock(db.Model):
   id = db.Column(db.Integer, primary_key=True)
   user_id = db.Column(db.Integer, db.ForeignKey('user.id'), nullable=False)
   symbol = db.Column(db.String(10), nullable=False)