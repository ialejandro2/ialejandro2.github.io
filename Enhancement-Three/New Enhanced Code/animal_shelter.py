# Example Python Code to Insert a Document 

from pymongo import MongoClient 
from bson.objectid import ObjectId 
import os
from pymongo.errors import PyMongoError

class AnimalShelter(object): 
    """ CRUD operations for Animal collection in MongoDB """ 

    def __init__(self, username=None, password=None):
        """Initialize the MongoDB connection using environment variables."""

        host = os.getenv("MONGO_HOST", "localhost")
        port = int(os.getenv("MONGO_PORT", "27017"))
        database_name = os.getenv("MONGO_DB", "aac")
        collection_name = os.getenv("MONGO_COLLECTION", "animals")

        username = username or os.getenv("MONGO_USERNAME")
        password = password or os.getenv("MONGO_PASSWORD")

        try:
            if username and password:
                from urllib.parse import quote_plus

                safe_username = quote_plus(username)
                safe_password = quote_plus(password)

                connection_string = (
                    f"mongodb://{safe_username}:{safe_password}@"
                    f"{host}:{port}/?authSource=admin"
                )
            elif not username and not password:
                connection_string = f"mongodb://{host}:{port}/"
            else:
                raise ValueError("Both MongoDB username and password are required.")

            self.client = MongoClient(
                connection_string,
                serverSelectionTimeoutMS=5000
            )

            self.client.admin.command("ping")

            self.database = self.client[database_name]
            self.collection = self.database[collection_name]

            print("MongoDB connection established successfully.")

        except (PyMongoError, ValueError) as error:
            if hasattr(self, "client"):
                self.client.close()

            raise ConnectionError(
                f"Unable to initialize MongoDB connection: {type(error).__name__}"
            ) from error

    # Create a method to return the next available record number for use in the create method
            
    # Complete this create method to implement the C in CRUD. 
    def create(self, data):
        """Insert a validated animal record into MongoDB."""

        if not isinstance(data, dict) or not data:
            raise ValueError("Animal data must be a non-empty dictionary.")

        try:
            result = self.collection.insert_one(data.copy())
            return result.acknowledged

        except PyMongoError as error:
            raise RuntimeError(
                "Unable to create animal record."
            ) from error

    # Create method to implement the R in CRUD.
    def read(self, query, page=1, page_size=20):
        """Retrieve animal records using validated, paginated queries."""

        if not isinstance(query, dict):
            raise ValueError("Query must be a dictionary.")

        if type(page) is not int or page < 1:
            raise ValueError("Page must be a positive integer.")

        if type(page_size) is not int or not 1 <= page_size <= 100:
            raise ValueError("Page size must be between 1 and 100.")

        try:
            skip_count = (page - 1) * page_size

            cursor = (
                self.collection.find(query)
                .sort("_id", 1)
                .skip(skip_count)
                .limit(page_size)
            )

            return list(cursor)

        except PyMongoError as error:
            raise RuntimeError(
                "Unable to retrieve animal records."
            ) from error
        
    #Create method for U in CRUD
    def update(self, query, new_values):
        """Safely update one matching animal record."""

        if not isinstance(query, dict) or not query:
            raise ValueError("Update query must be a non-empty dictionary.")

        if not isinstance(new_values, dict) or not new_values:
            raise ValueError("Update values must be a non-empty dictionary.")

        if "_id" in new_values:
            raise ValueError("The _id field cannot be modified.")

        if any(key.startswith("$") or "." in key for key in new_values):
            raise ValueError("Invalid update field name.")

        try:
            result = self.collection.update_one(
                query,
                {"$set": new_values}
            )
            return result.modified_count

        except PyMongoError as error:
            raise RuntimeError(
                "Unable to update animal record."
            ) from error
        
    #Create method for D in CRUD
    def delete(self, query):
        """Safely delete one matching animal record."""

        if not isinstance(query, dict) or not query:
            raise ValueError("Delete query must be a non-empty dictionary.")

        try:
            result = self.collection.delete_one(query)
            return result.deleted_count

        except PyMongoError as error:
            raise RuntimeError(
                "Unable to delete animal record."
            ) from error

    # Create indexes to improve common animal queries
    def create_indexes(self):
        """Create indexes to improve common animal queries."""

        try:
            self.collection.create_index(
                "animal_id",
                name="idx_animal_id"
            )

            self.collection.create_index(
            [("animal_type", 1), ("breed", 1)],
            name="idx_animal_type_breed"
            )

            return True

        except PyMongoError as error:
            raise RuntimeError(
                "Unable to create database indexes."
            ) from error