
import { Component, OnInit } from '@angular/core';
import { CommonModule } from '@angular/common';
import { Router } from '@angular/router';
import {
  FormBuilder,
  FormGroup,
  Validators,
  ReactiveFormsModule
} from '@angular/forms';

import { TripDataService } from '../services/trip-data.service';
import { Trip } from '../models/trip';

@Component({
  selector: 'app-edit-trip',
  standalone: true,
  imports: [CommonModule, ReactiveFormsModule],
  templateUrl: './edit-trip.component.html',
  styleUrl: './edit-trip.component.css'
})
export class EditTripComponent implements OnInit {

  public editForm!: FormGroup;
  trip!: Trip;
  submitted = false;
  message: string = '';

  constructor(
    private formBuilder: FormBuilder,
    private router: Router,
    private tripDataService: TripDataService
  ) { }

  ngOnInit(): void {

    // Retrieve the stored trip code
    const tripCode = localStorage.getItem('tripCode');

    if (!tripCode) {
      alert("Something wrong, couldn't find where I stashed tripCode!");
      this.router.navigate(['']);
      return;
    }

    console.log('EditTripComponent::ngOnInit');
    console.log('tripCode: ' + tripCode);

    // Initialize the edit form
    this.editForm = this.formBuilder.group({
      _id: [],
      code: [tripCode, Validators.required],
      name: ['', Validators.required],
      length: ['', Validators.required],
      start: ['', Validators.required],
      resort: ['', Validators.required],
      perPerson: ['', Validators.required],
      image: ['', Validators.required],
      description: ['', Validators.required]
    });

    // Retrieve the trip from the API
    this.tripDataService.getTrip(tripCode)
      .subscribe({
        next: (value: Trip) => {
          this.trip = value;

          // Populate the form with the retrieved trip
          this.editForm.patchValue({
          ...value,
          start: value.start
          ? new Date(value.start).toISOString().split('T')[0]
          : ''
});

          this.message = 'Trip: ' + tripCode + ' retrieved';
          console.log(this.message);
        },

        error: (error: any) => {
          console.error('Error retrieving trip:', error);

          this.message = error.status === 404
            ? 'The requested trip could not be found.'
            : 'Unable to retrieve trip information.';
        }
      });
  }

  public onSubmit(): void {
    this.submitted = true;

    if (this.editForm.valid) {
      this.tripDataService.updateTrip(this.editForm.value)
        .subscribe({
          next: (value: Trip) => {
            console.log('Trip updated successfully:', value);
            this.router.navigate(['']);
          },

          error: (error: any) => {
            console.error('Error updating trip:', error);

            this.message = error.error?.message ||
              'Unable to update trip.';
          }
        });
    }
  }

  // Get the form controls for validation
  get f() {
    return this.editForm.controls;
  }
}
