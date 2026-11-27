package validation;
public class IntegerValidator implements Validatable
	{public boolean validate(String value)
    	{try
        	{Integer.parseInt(value);
             return true;}
         catch(NumberFormatException e)
        	{return false;}}}