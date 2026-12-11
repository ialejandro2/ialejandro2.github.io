# Example Python Code to Insert a Document 

from pymongo import MongoClient 
from bson.objectid import ObjectId 

class AnimalShelter(object): 
    """ CRUD operations for Animal collection in MongoDB """ 

    def __init__(self, username, password): 
        # Initializing the MongoClient. This helps to access the MongoDB 
        # databases and collections. This is hard-wired to use the aac 
        # database, the animals collection, and the aac user. 
        # 
        # You must edit the password below for your environment. 
        # 
        # Connection Variables 
        # 
        HOST = 'localhost' 
        PORT = 27017 
        DB = 'aac' 
        COL = 'animals' 
        # 
        # Initialize Connection 
        # 
        self.client = MongoClient(f'mongodb://{username}:{password}@{HOST}:{PORT}/?authSource=admin') 
        self.database = self.client[DB] 
        self.collection = self.database[COL] 

    # Create a method to return the next available record number for use in the create method
            
    # Complete this create method to implement the C in CRUD. 
    def create(self, data):
        if data is not None:
            self.database.animals.insert_one(data)
            return True
        else:
            return False

    # Create method to implement the R in CRUD.
    def read(self, query):
        results =[]
        if query is not None:
            cursor = self.database.animals.find(query)
            for document in cursor:
                results.append(document)
            return results
        
    #Create method for U in CRUD
    def update(self, query, new_values):
        if query is not None and new_values is not None:
            result = self.database.animals.update_many(query, {"$set": new_values})
            return result.modified_count
        else:
            return 0
        
    #Create method for D in CRUD
    def delete(self,query):
        if query is not None:
            result = self.database.animals.delete_many(query)
            return result.deleted_count
        else:
            return 0