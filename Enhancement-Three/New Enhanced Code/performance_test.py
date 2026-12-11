
import os
import random
from animal_shelter import AnimalShelter

# Always use the separate capstone test database.
os.environ["MONGO_DB"] = "aac_capstone_test"

shelter = AnimalShelter()

try:
    collection = shelter.collection

    # Generate 1,000 fictional animal records.
    # Upsert avoids creating duplicates when rerunning the test.
    animals = ["Dog", "Cat", "Rabbit"]
    breeds = ["Labrador", "Beagle", "Domestic Shorthair", "Mixed"]

    random.seed(42)

    for i in range(1000):
        animal_id = f"PERF{i:04d}"

        collection.update_one(
            {"animal_id": animal_id},
            {
                "$set": {
                    "name": f"TestAnimal{i}",
                    "animal_type": random.choice(animals),
                    "breed": random.choice(breeds),
                    "age_upon_outcome_in_weeks": random.randint(4, 200)
                }
            },
            upsert=True
        )

    print("Performance test records prepared.")
    print("Total records:", collection.count_documents({}))

    # Ensure the indexes exist.
    shelter.create_indexes()

    query = {"animal_id": "PERF0999"}

    # Test using the animal_id index.
    indexed = (
        collection.find(query)
        .hint("idx_animal_id")
        .explain()["executionStats"]
    )

    # Force a collection scan without an index.
    scanned = shelter.database.command(
        "explain",
        {
            "find": collection.name,
            "filter": query,
            "hint": {"$natural": 1}
        },
        verbosity="executionStats"
    )["executionStats"]

    print("\nINDEXED QUERY")
    print("Documents examined:", indexed["totalDocsExamined"])
    print("Index keys examined:", indexed["totalKeysExamined"])
    print("Execution time (ms):", indexed["executionTimeMillis"])

    print("\nCOLLECTION SCAN")
    print("Documents examined:", scanned["totalDocsExamined"])
    print("Index keys examined:", scanned["totalKeysExamined"])
    print("Execution time (ms):", scanned["executionTimeMillis"])

finally:
    shelter.client.close()
