package validation;
public class BooleanValidator implements Validatable
	{public boolean validate(String value)
    	{return value.equals("true") || value.equals("false");}}